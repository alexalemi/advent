(ns notebook
  "Literate notebooks for jolt, ported from Clove's clerk.clj.

      jolt run -m notebook notebook.clj [port]    live server, reloads on save
      jolt run -m notebook somedir/ [port]        shows whichever .clj was saved last
      jolt run -m notebook notebook.clj -o x.html static page

  A notebook is an ordinary .clj file: top-level ;; comments render as markdown,
  every top-level form is a cell, and single-; comments are invisible. Directives
  above a form: ;; @clerk:hide-code  ;; @clerk:hide-result. If any line is a
  `;; %%` marker, a cell is instead all the code between markers or prose, and
  only its last value shows. judge tests show their verdicts; the file is never
  edited. Clove's standalone (-S) pages are left out: they embed Clove itself."
  (:require [clojure.java.io :as io]
            [clojure.string :as str])
  (:import [java.net InetAddress ServerSocket]))

(declare pr-bounded)

;; ── cell parser ──
;; Line scanner: track paren depth and in-string across lines; prose and
;; directives are only recognized at depth 0 between forms.

(defn scan-line
  "Advance [depth in-string?] across one line of code."
  [line depth instr]
  (loop [i 0 d depth instr instr]
    (if (>= i (count line))
      [d instr]
      (let [c (subs line i (inc i))]
        (cond
          instr (cond (= c "\\") (recur (+ i 2) d true)
                      (= c "\"") (recur (inc i) d false)
                      :else      (recur (inc i) d true))
          (= c "\\") (recur (+ i 2) d false)          ; char literal: \( \"
          (= c ";")  [d false]                       ; comment to EOL
          (= c "\"") (recur (inc i) d true)
          (str/includes? "([{" c) (recur (inc i) (inc d) false)
          (str/includes? ")]}" c) (recur (inc i) (dec d) false)
          :else (recur (inc i) d false))))))

(defn percent-marker? [t] (boolean (re-matches #";; ?%%.*" t)))

(defn parse
  "Notebook source → cells [{:kind :md :text s} {:kind :code :text s :dirs m}].
  Modes: nil (between cells), :md, :code (inside an unfinished form), and
  :gap (percent mode only: a code cell is open, between complete forms)."
  [src]
  (let [lines (str/split src #"\n")
        pct? (boolean (some (fn [l] (percent-marker? (str/trim l))) lines))
        drop-blanks (fn [a] (loop [a a]
                              (if (and (seq a) (= (str/trim (peek a)) "")) (recur (pop a)) a)))
        flush-cell (fn [cells mode acc dirs]
                     (let [acc (drop-blanks acc)]
                       (if (empty? acc)
                         cells
                         (conj cells (if (= mode :md)
                                       {:kind :md :text (str/join "\n" acc)}
                                       {:kind :code :text (str/join "\n" acc)
                                        :dirs dirs})))))
        ;; directives are pending for the NEXT code cell; once a code cell is
        ;; flushed, its directives are spent
        dirs-after (fn [mode dirs] (if (= mode :gap) {} dirs))]
    (loop [lines lines
           cells [] mode nil acc [] depth 0 instr false dirs {}]
      (if (empty? lines)
        (flush-cell cells mode acc dirs)
        (let [line (first lines)
              more (rest lines)
              t (str/trim line)]
          (if (= mode :code)
            ;; inside a form: accumulate until depth returns to 0
            (let [[d i2] (scan-line line depth instr)
                  acc (conj acc line)]
              (cond
                (or (> d 0) i2) (recur more cells :code acc d i2 dirs)
                pct?            (recur more cells :gap acc 0 false dirs)
                :else (recur more (flush-cell cells :code acc dirs) nil [] 0 false {})))
            ;; at top level
            (cond
              ;; percent marker: ;; %% [title] — always a cell boundary
              (and pct? (percent-marker? t))
              (recur more (flush-cell cells mode acc dirs) nil [] 0 false
                     (dirs-after mode dirs))
              ;; directive: ;; @clerk:name [arg] — applies to the next code cell
              (re-matches #";; ?@clerk:.*" t)
              (let [[_ nm arg] (re-matches #";; ?@clerk:(\S+) ?(.*)" t)]
                (recur more (flush-cell cells mode acc dirs) nil []
                       0 false (assoc (dirs-after mode dirs) nm (if (= arg "") true arg))))
              ;; prose: top-level ;; comment
              (str/starts-with? t ";;")
              (let [text (subs t 2)
                    text (if (str/starts-with? text " ") (subs text 1) text)]
                (if (= mode :md)
                  (recur more cells :md (conj acc text) 0 false dirs)
                  (recur more (flush-cell cells mode acc dirs) :md [text]
                         0 false (dirs-after mode dirs))))
              ;; blank: paragraph break in prose, kept inside a percent cell,
              ;; separator otherwise
              (= t "")
              (if (contains? #{:md :gap} mode)
                (recur more cells mode (conj acc "") 0 false dirs)
                (recur more (flush-cell cells mode acc dirs) nil [] 0 false dirs))
              ;; single-; comment: part of an open percent cell's source,
              ;; otherwise invisible (not rendered, not code)
              (str/starts-with? t ";")
              (if (= mode :gap)
                (recur more cells :gap (conj acc line) 0 false dirs)
                (recur more cells mode acc 0 false dirs))
              ;; code line
              :else
              (let [[cells acc] (if (= mode :gap)
                                  [cells (conj acc line)]
                                  [(flush-cell cells mode acc dirs) [line]])
                    [d i2] (scan-line line 0 false)]
                (cond
                  (or (> d 0) i2) (recur more cells :code acc d i2 dirs)
                  pct?            (recur more cells :gap acc 0 false dirs)
                  :else (recur more (flush-cell cells :code acc dirs) nil [] 0 false {}))))))))))

;; ── evaluation ──

;; ── judge tests ──
;; Under the judge runner (test expr expected) and friends are snapshots; in a
;; plain run they expand to nothing. A notebook checks them and shows the
;; verdict, but never edits the file. This repeats judge.cljc's comparisons
;; instead of requiring it, so a notebook without judge needs no judge.cljc.

(def judge-kinds
  {"test" :test "test-error" :error "test-stdout" :stdout "trust" :trust})

(defn judge-kind
  "The judge kind of a form, judging by its head's name alone, or nil."
  [form]
  (when (and (seq? form) (symbol? (first form)))
    (judge-kinds (name (first form)))))

(defn judge-form?
  "Does the form's head really name judge's macro here? (use judge) copies the
  macro into the namespace, so compare what the vars hold, not the vars."
  [form]
  (let [j (resolve (symbol "judge" (name (first form))))
        v (resolve (first form))]
    (boolean (and j v (some? @j) (some? @v) (identical? @j @v)))))

(defn judge-pr [v]
  (if (seq? v) (str "'" (pr-bounded v)) (pr-bounded v)))

(defn judge-run
  "Check one judge form: {:status :pass|:fail|:new|:error :actual :expected},
  the last two printed."
  [form]
  (let [kind (judge-kind form)
        expr (second form)
        wants (drop 2 form)
        verdict (fn [actual want ok? show]
                  (if (seq wants)
                    {:status (if ok? :pass :fail) :actual (show actual) :expected (show want)}
                    {:status :new :actual (show actual)}))]
    (try
      (case kind
        ;; a filled trust is never re-run
        :trust (if (seq wants)
                 {:status :pass :actual (judge-pr (eval (first wants)))}
                 {:status :new :actual (judge-pr (eval expr))})
        :test (let [got (eval expr)
                    want (when (seq wants) (eval (first wants)))]
                (verdict got want (= got want) judge-pr))
        :error (let [msg (try (eval expr) nil
                              (catch Throwable e (or (ex-message e) "")))
                     want (when (seq wants) (eval (first wants)))]
                 (if (nil? msg)
                   {:status :error :actual "did not throw"}
                   (verdict msg want (= msg want) pr-str)))
        :stdout (let [val (atom nil)
                      out (with-out-str (reset! val (eval expr)))
                      got (if (nil? @val) [out] [out @val])
                      want (mapv eval wants)]
                  (verdict got want (= got want)
                           (fn [xs] (str/join " " (map judge-pr xs))))))
      (catch Throwable e {:status :error :actual (ex-message e)}))))

(def judge-results (atom []))

(defn judge-step
  "Run a form that looks like a judge test: check it if it is one, else eval
  it. Decided when the form is reached, so a require earlier in the cell counts."
  [form]
  (if (judge-form? form)
    (do (swap! judge-results conj (judge-run form)) nil)
    (eval form)))

(defn judge-rewrite
  "Cell form (do f ...): top-level forms that look like judge tests become
  judge-step calls. Any other cell comes back untouched."
  [cell]
  (if (some judge-kind (rest cell))
    (apply list 'do (map (fn [f] (if (judge-kind f)
                                   (list 'notebook/judge-step (list 'quote f))
                                   f))
                         (rest cell)))
    cell))

(defn check-closers!
  "A stray closer would end the wrapping (do ...) early and silently drop the
  rest of the cell, so make it an error."
  [text]
  (when-not (= :notebook/end (try (last (read-string (str "[" text "\n:notebook/end]")))
                               (catch Throwable e nil)))
    (throw (ex-info "unmatched closing delimiter" {}))))

(defn eval-cell
  "Eval one code cell in the root env. Captures stdout; isolates errors. A cell
  with judge tests also gets :tests, their verdicts."
  [text]
  (let [val (atom nil)
        err (atom nil)
        _ (reset! judge-results [])
        out (with-out-str
              ;; a def cell shows (and caches) the value, as Clerk does
              (try (let [cell (read-string (str "(do " text "\n)"))]
                     (check-closers! text)
                     (reset! val (let [v (eval (judge-rewrite cell))]
                                   (if (var? v) @v v))))
                   (catch Throwable e (reset! err (or (ex-message e) (str e))))))
        res {:value @val :error @err :out out}]
    (if (seq @judge-results)
      (assoc res :tests @judge-results)
      res)))

;; ── incremental cache ──
;; Live editing re-renders the whole file on every save; naively that
;; re-evaluates every cell each time. We cache each code cell's eval RESULT
;; under a content key that folds in the cell text PLUS the keys of the earlier
;; cells it depends on — a cell depends on an earlier one when it refers to a
;; symbol that one defines (the def name is in a cell's refs too, so a redef
;; depends on the earlier def). So editing a cell re-runs it and everything
;; downstream, while untouched cells are reused.
;;
;; To keep the shared mutable env correct in CELL ORDER regardless of what
;; changed, a cached simple-def cell REPLAYS its binding each render (rebinds
;; the name to the cached value, no recompute) — so a later redef always wins,
;; and removing a redef falls back to the earlier def. Expression cells have no
;; env effect, so a cache hit just reuses them; macro/type/multi-form defs
;; (which we can't replay by value) recompute. Net: only changed cells and
;; their dependents recompute, but a def's expensive body never re-runs when
;; unchanged. Keyed by text (not value), so a whitespace edit to a dependency
;; still invalidates dependents: safe, just less optimal than nippy Clerk.

(def eval-cache (atom {}))

(defn syms-in
  "Every symbol appearing anywhere in a read form (an over-approx of refs)."
  [form]
  (cond
    (symbol? form) #{form}
    (or (seq? form) (vector? form) (set? form))
      (reduce (fn [a f] (into a (syms-in f))) #{} (seq form))
    (map? form)
      (reduce (fn [a kv] (into (into a (syms-in (first kv)))
                               (syms-in (second kv)))) #{} (seq form))
    :else #{}))

(def def-heads
  #{'def 'defn 'defn- 'defmacro 'defonce 'defmulti 'defrecord 'deftype})

(defn form-defs
  "Top-level names a form defines (for dependency tracking), or nil."
  [form]
  (when (and (seq? form) (symbol? (first form)))
    (cond
      (contains? def-heads (first form))
        (when (symbol? (second form)) #{(second form)})
      (= 'declare (first form)) (set (filter symbol? (rest form)))
      :else nil)))

(defn cell-analyze
  "{:defs #{names} :refs #{symbols}} for a cell's source (read errors -> empty)."
  [text]
  (let [forms (try (read-string (str "[" text "\n]")) (catch Throwable _ []))]
    {:defs (reduce (fn [a f] (into a (or (form-defs f) #{}))) #{} forms)
     :refs (reduce (fn [a f] (into a (syms-in f))) #{} forms)}))

(defn cell-key [text dep-keys]
  (hash [text (vec (sort dep-keys))]))

(defn simple-def-name
  "If a cell is exactly one simple def (def/defn/defn-/defonce name ...), the
  name — whose value we can re-assert from cache without recomputing the body.
  Expression cells and macro/type/multi-form defs return nil."
  [text]
  (let [forms (try (read-string (str "[" text "\n]")) (catch Throwable _ []))]
    (when (= 1 (count forms))
      (let [f (first forms)]
        (when (and (seq? f)
                   (contains? #{'def 'defn 'defn- 'defonce} (first f))
                   (symbol? (second f)))
          (second f))))))

(defn replay-def!
  "Re-assert name -> cached value WITHOUT recomputing the body."
  [name value]
  (intern *ns* name value))

(defn ns-cell?
  "Does the cell switch namespace? It must run on every render."
  [text]
  (boolean (some (fn [f] (and (seq? f) (contains? #{'ns 'in-ns} (first f))))
                 (try (read-string (str "[" text "\n]")) (catch Throwable _ [])))))

;; ── html escaping + markdown subset ──

(defn escape [s]
  (-> (str s)
      (str/replace "&" "&amp;")
      (str/replace "<" "&lt;")
      (str/replace ">" "&gt;")))

(defn splice
  "Replace the leftmost re-find hit with (render groups), recursing on the
  text either side. Backref-free substitute for regex replace."
  [s re render recur-fn]
  (if-let [m (re-find re s)]
    (let [whole (if (vector? m) (first m) m)
          i (str/index-of s whole)]
      (str (recur-fn (subs s 0 i))
           (render m)
           (recur-fn (subs s (+ i (count whole))))))
    nil))

(defn inline-fmt
  "Links, bold, italic on already-escaped text (no backtick content)."
  [s]
  (or (splice s #"\[([^\]]+)\]\(([^)]+)\)"
                         (fn [[_ text url]]
                           (str "<a href=\"" url "\">" text "</a>"))
                         inline-fmt)
      (splice s #"\*\*([^*]+)\*\*"
                         (fn [[_ b]] (str "<strong>" b "</strong>"))
                         inline-fmt)
      (splice s #"\*([^*]+)\*"
                         (fn [[_ i]] (str "<em>" i "</em>"))
                         inline-fmt)
      s))

(defn inline
  "Inline markdown: split on backticks — odd segments are code spans."
  [s]
  (let [parts (str/split s #"`" -1)]
    (str/join ""
      (map-indexed (fn [i p]
                     (if (odd? i)
                       (str "<code>" (escape p) "</code>")
                       (inline-fmt (escape p))))
                   parts))))

(declare hl)

(def clj-fence-langs #{"" "clj" "clojure" "cljc" "cljs" "edn"})

(defn md->html
  "Markdown subset: #/##/### headers, - and 1. lists (a line that doesn't
  start a new block continues the open item), ``` fenced code (Clojure
  fences highlighted), > quotes, | tables |, paragraphs, inline
  code/links/bold/italic.
  $...$ passes through untouched for KaTeX."
  [text]
  (let [inl inline
        cells (fn [row] (mapv str/trim (str/split (str/replace (subs row 1) #"\|$" "") #"\|" -1)))
        ;; | a | b | rows; the |---| row after the first marks it a header,
        ;; and a header of empty cells is dropped
        table (fn [rows]
                (let [sep? (fn [r] (re-matches #"[|:\s-]+" r))
                      [head body] (if (and (second rows) (sep? (second rows)))
                                    [(cells (first rows)) (drop 2 rows)]
                                    [nil rows])
                      tr (fn [tag cs] (str "<tr>" (apply str (map (fn [c] (str "<" tag ">" (inl c) "</" tag ">")) cs)) "</tr>"))]
                  (str "<table>"
                       (when (some seq head) (str "<thead>" (tr "th" head) "</thead>"))
                       "<tbody>" (apply str (map (fn [r] (tr "td" (cells r))) body)) "</tbody></table>")))
        close-item (fn [st]
                     (if (:item st)
                       (assoc st :item nil
                                 :html (str (:html st) "<li>" (inl (str/join " " (:item st))) "</li>"))
                       st))
        ;; close every open block: paragraph, list, quote
        close (fn [st]
                (let [st (close-item st)
                      h (:html st)
                      h (if (seq (:para st)) (str h "<p>" (inl (str/join " " (:para st))) "</p>") h)
                      h (case (:list st) :ul (str h "</ul>") :ol (str h "</ol>") h)
                      h (if (seq (:quote st))
                          (str h "<blockquote>" (md->html (str/join "\n" (:quote st))) "</blockquote>")
                          h)
                      h (if (seq (:table st)) (str h (table (:table st))) h)]
                  (assoc st :html h :para [] :list nil :quote [] :table [])))
        start-item (fn [st kind item]
                     (let [st (if (= (:list st) kind)
                                (close-item st)
                                (let [c (close st)]
                                  (assoc c :list kind
                                           :html (str (:html c) (if (= kind :ol) "<ol>" "<ul>")))))]
                       (assoc st :item [item])))
        emit (fn [st tag body] (let [c (close st)] (assoc c :html (str (:html c) "<" tag ">" (inl body) "</" tag ">"))))
        code (fn [{:keys [lang lines]}]
               (let [src (str/join "\n" lines)]
                 (str "<pre class=\"src\">"
                      (if (contains? clj-fence-langs lang) (hl src) (escape src))
                      "</pre>")))]
    (loop [lines (str/split text #"\n")
           st {:html "" :para [] :list nil :item nil :quote [] :table [] :fence nil}]
      (if (empty? lines)
        (:html (close (if (:fence st)          ; unterminated fence: keep it
                        (assoc st :html (str (:html st) (code (:fence st))) :fence nil)
                        st)))
        (let [raw (first lines)
              t (str/trim raw)
              more (rest lines)]
          (cond
            (:fence st)
            (if (str/starts-with? t "```")
              (recur more (assoc st :html (str (:html st) (code (:fence st))) :fence nil))
              (recur more (update-in st [:fence :lines] conj raw)))
            (str/starts-with? t "```")
            (recur more (assoc (close st) :fence {:lang (str/trim (subs t 3)) :lines []}))
            (str/starts-with? t "### ") (recur more (emit st "h3" (subs t 4)))
            (str/starts-with? t "## ")  (recur more (emit st "h2" (subs t 3)))
            (str/starts-with? t "# ")   (recur more (emit st "h1" (subs t 2)))
            (str/starts-with? t "- ")   (recur more (start-item st :ul (subs t 2)))
            (re-matches #"\d+\. .*" t)  (recur more (start-item st :ol (second (re-matches #"\d+\. (.*)" t))))
            (or (= t ">") (str/starts-with? t "> "))
            (let [st (if (seq (:quote st)) st (close st))]
              (recur more (update st :quote conj (if (= t ">") "" (subs t 2)))))
            (and (str/starts-with? t "|") (not (:item st)))
            (let [st (if (seq (:table st)) st (close st))]
              (recur more (update st :table conj t)))
            (= t "") (recur more (close st))
            (:item st)           (recur more (update st :item conj t))     ; wrapped list item
            (seq (:quote st))    (recur more (update st :quote conj t))    ; lazy quote line
            :else                (recur more (update st :para conj t))))))))

;; ── code syntax highlighting (server-side, span classes) ──

(defn scan-while [s i pred]
  (loop [j i]
    (if (and (< j (count s)) (pred (subs s j (inc j)))) (recur (inc j)) j)))

;; Special forms + the def/macro family get their own colour so the most
;; salient tokens (defn, let, if, map-position keywords) actually stand out.
(def hl-specials
  #{"def" "defn" "defn-" "defmacro" "defmulti" "defmethod" "defrecord"
    "defprotocol" "deftype" "definline" "let" "letfn" "fn" "loop" "recur"
    "if" "if-not" "if-let" "if-some" "when" "when-not" "when-let" "when-some"
    "cond" "condp" "case" "do" "doseq" "dotimes" "for" "while" "try" "catch"
    "finally" "throw" "quote" "var" "ns" "require" "use" "import" "binding"
    "and" "or" "not" "->" "->>" "as->" "some->" "some->>" "cond->" "cond->>"
    "fn*" "let*" "lazy-seq" "delay" "future" "declare" "in-ns"})

(defn hl
  "Code → HTML with .com .str .kwd .lit .pun .spe spans."
  [code]
  (let [n (count code)
        token-char? (fn [c] (not (or (str/blank? c) (str/includes? "()[]{}\";" c))))]
    (loop [i 0 out ""]
      (if (>= i n)
        out
        (let [c (subs code i (inc i))]
          (cond
            (= c ";")
            (let [j (or (str/index-of code "\n" i) n)]
              (recur j (str out "<span class=\"com\">" (escape (subs code i j)) "</span>")))
            (= c "\"")
            (let [j (loop [k (inc i)]
                      (cond (>= k n) n
                            (= (subs code k (inc k)) "\\") (recur (+ k 2))
                            (= (subs code k (inc k)) "\"") (inc k)
                            :else (recur (inc k))))]
              (recur j (str out "<span class=\"str\">" (escape (subs code i j)) "</span>")))
            (and (= c "\\") (< (inc i) n))
            (let [j (scan-while code (+ i 2) token-char?)]
              (recur j (str out "<span class=\"str\">" (escape (subs code i j)) "</span>")))
            (= c ":")
            (let [j (scan-while code (inc i) token-char?)]
              (recur j (str out "<span class=\"kwd\">" (escape (subs code i j)) "</span>")))
            (str/includes? "0123456789" c)
            (let [j (scan-while code i token-char?)]
              (recur j (str out "<span class=\"lit\">" (escape (subs code i j)) "</span>")))
            (str/includes? "()[]{}" c)
            (recur (inc i) (str out "<span class=\"pun\">" (escape c) "</span>"))
            (token-char? c)
            (let [j (scan-while code i token-char?)
                  tok (subs code i j)]
              (recur j (str out (if (contains? hl-specials tok)
                                  (str "<span class=\"spe\">" (escape tok) "</span>")
                                  (escape tok)))))
            :else (recur (inc i) (str out (escape c)))))))))

;; ── viewers ──
;; Last registered wins. (notebook/register-viewer! pred render) from notebook
;; code customizes display; render returns an HTML string.

(def viewers (atom []))

(defn register-viewer! [pred render]
  (swap! viewers conj {:pred pred :render render}))

(defn table-row [tag cells]
  (str "<tr>" (str/join "" (map (fn [c] (str "<" tag ">" (escape (pr-bounded c)) "</" tag ">")) cells)) "</tr>"))

;; map → two-column key/value table
(register-viewer!
  (fn [v] (map? v))
  (fn [m]
    (str "<table>"
         (str/join "" (map (fn [[k v]] (table-row "td" [k v])) (seq m)))
         "</table>")))

;; seq of same-keyed maps → 2D table
(register-viewer!
  (fn [v] (and (sequential? v) (seq v) (every? map? v)))
  (fn [rows]
    (let [cols (keys (first rows))]
      (str "<table>"
           (table-row "th" cols)
           (str/join "" (map (fn [r] (table-row "td" (map (fn [k] (get r k)) cols))) rows))
           "</table>"))))

;; string that looks like markup → raw html (charts, svg, images)
(register-viewer!
  (fn [v] (and (string? v) (str/starts-with? v "<")))
  (fn [s] (str "<div class=\"raw\">" s "</div>")))

;; Bound a possibly-infinite/huge seq before printing — realize at most 100
;; elements so an infinite lazy seq (e.g. (iterate inc 0)) can't hang the
;; render. (count (take 101 v)) realizes ≤101 elements, never the whole seq.
(defn long-seq? [v]
  (and (sequential? v) (> (count (take 101 v)) 100)))

(defn pr-bounded [v]
  (if (long-seq? v)
    (str "(" (str/join " " (map pr-bounded (take 100 v))) " …)")
    (pr-str v)))

(defn render-value [v]
  (if (long-seq? v)
    (str "<pre class=\"value\">" (escape (pr-bounded v)) "</pre>")
    (or (some (fn [{:keys [pred render]}]
                (when (try (pred v) (catch Throwable e nil)) (render v)))
              (reverse @viewers))
        (str "<pre class=\"value\">" (escape (pr-str v)) "</pre>"))))

;; (notebook/html "<svg>...</svg>") — explicit raw-html marker for notebooks
(defn html [s] (str s))

;; ── cell + page rendering ──

(defn render-md [c]
  (str "<section class=\"cell md\">" (md->html (:text c)) "</section>"))

(defn render-test [{:keys [status actual expected]}]
  (let [mark (fn [m] (str "<span class=\"mark\">" m "</span> "))
        line (fn [label v] (str label (escape v)))]
    (str "<pre class=\"judge " (name status) "\">"
         (case status
           :pass (str (mark "✓") (line "" actual))
           :fail (str (mark "✗") (line "got      " actual) "\n" (line "  expected " expected))
           :new (str (mark "○") (line "not recorded yet: " actual))
           :error (str (mark "✗") (line "" actual)))
         "</pre>")))

(defn render-code
  "Render an ALREADY-evaluated code cell (result r) to HTML."
  [c r]
  (let [dirs (:dirs c)]
    (str "<section class=\"cell code" (when (:error r) " bad") "\">"
         (when-not (get dirs "hide-code")
           (str "<pre class=\"src\">" (hl (:text c)) "</pre>"))
         (when (seq (:out r))
           (str "<pre class=\"out\">" (escape (:out r)) "</pre>"))
         (cond
           (:error r) (str "<pre class=\"err\">" (escape (:error r)) "</pre>")
           (get dirs "hide-result") ""
           (nil? (:value r)) ""
           (fn? (:value r)) ""          ; defn cells: the source is the story
           ;; printing can realize a lazy value, and that can throw
           :else (try (render-value (:value r))
                      (catch Throwable e
                        (str "<pre class=\"err\">" (escape (or (ex-message e) (str e))) "</pre>"))))
         ;; verdicts show even when the result is hidden
         (str/join "" (map render-test (:tests r)))
         "</section>")))

(defn render-cell
  "Render a single cell with no caching (md, or eval+render a code cell)."
  [c]
  (if (= (:kind c) :md)
    (render-md c)
    (render-code c (eval-cell (:text c)))))

(def css "
:root {
  color-scheme: light dark;
  --paper:     #fbfbfd;
  --surface:   #f0f2f6;
  --ink:       #1c2230;
  --ink-soft:  #586174;
  --rule:      #d9dde6;
  --link:      #1f4fbf;
  --accent:    #2563eb;
  --err:       #b3261e;
  --err-bg:    #fdeceb;
  --hl-com:    #5f687b;
  --hl-str:    #8a4b08;
  --hl-kwd:    #1f4fbf;
  --hl-lit:    #7a3fa0;
  --hl-pun:    #5f687b;
  --hl-spe:    #1c2230;
  --pass:      #1a7a4c;
  --font-head: system-ui, -apple-system, 'Segoe UI', Roboto, sans-serif;
  --font-body: system-ui, -apple-system, 'Segoe UI', Roboto, sans-serif;
  --font-mono: ui-monospace, 'JetBrains Mono', 'SF Mono', Menlo, Consolas, monospace;
}
@media (prefers-color-scheme: dark) {
  :root {
    --paper:     #12151c;
    --surface:   #1b202a;
    --ink:       #e4e7ee;
    --ink-soft:  #a3abbb;
    --rule:      #303746;
    --link:      #8fb4ff;
    --accent:    #5b8dff;
    --err:       #ff9d94;
    --err-bg:    #38201f;
    --hl-com:    #939cae;
    --hl-str:    #f0b878;
    --hl-kwd:    #8fb4ff;
    --hl-lit:    #cfa5f0;
    --hl-pun:    #939cae;
    --hl-spe:    #ffffff;
    --pass:      #6fd3a0;
  }
}
body{background:var(--paper);color:var(--ink);margin:0;
     font:16px/1.65 var(--font-body)}
main{max-width:760px;margin:2.5rem auto;padding:0 1.2rem}
h1,h2,h3,h4{font-family:var(--font-head);font-weight:700;line-height:1.25;color:var(--ink)}
h1{font-size:2rem;margin:.2rem 0 1.2rem;padding-bottom:.5rem;border-bottom:3px solid var(--accent);letter-spacing:-.02em}
h2{font-size:1.45rem;margin-top:2.2rem}
h1 code,h2 code,h3 code{font-size:.85em}
a{color:var(--link);text-decoration-color:var(--accent);text-underline-offset:.18em}
a:hover{text-decoration-thickness:2px}
pre,code,textarea{font:13.5px/1.55 var(--font-mono);font-variant-ligatures:none;font-feature-settings:'liga' 0,'calt' 0}
p>code,li>code{background:var(--surface);padding:.05em .3em;border-radius:4px}
.cell{margin:1.1rem 0}
pre{overflow-x:auto;margin:0}
.src{background:var(--surface);padding:.7rem .95rem;border:1px solid var(--rule);border-radius:4px}
.out{border-left:3px dashed var(--rule);padding:.25rem .95rem;color:var(--ink-soft);margin-top:.45rem}
.err{border-left:3px solid var(--err);background:var(--err-bg);color:var(--err);
     padding:.5rem .95rem;margin-top:.45rem;border-radius:0 4px 4px 0}
.judge{border-left:3px solid var(--accent);padding:.25rem .95rem;margin-top:.45rem}
.judge.new{border-left-style:dashed;color:var(--ink-soft)}
.judge .mark{font-weight:700}
.judge.pass{border-color:var(--pass)}
.judge.pass .mark{color:var(--pass)}
.judge.fail,.judge.error{border-color:var(--err);background:var(--err-bg);color:var(--err)}
.value{border-left:3px solid var(--accent);padding:.25rem .95rem;margin-top:.45rem}
.raw{margin-top:.45rem}
table{border-collapse:collapse;margin-top:.45rem;font:13.5px/1.5 var(--font-mono)}
td,th{border:1px solid var(--rule);padding:.22rem .6rem;text-align:left}
th{background:var(--surface);color:var(--link);font-weight:600}
.md table{font:15px/1.5 var(--font-body)}
blockquote{margin:1rem 0;padding:.1rem 1rem;border-left:3px solid var(--accent);color:var(--ink-soft)}
hr{border:0;border-top:1px solid var(--rule);margin:2rem 0}
.com{color:var(--hl-com);font-style:italic}.str{color:var(--hl-str)}.kwd{color:var(--hl-kwd)}
.lit{color:var(--hl-lit)}.pun{color:var(--hl-pun)}.spe{color:var(--hl-spe);font-weight:600}
footer{max-width:760px;margin:3rem auto 2rem;padding:0 1.2rem;font:13px var(--font-head);color:var(--ink-soft)}
@media (max-width:600px){body{font-size:16px}main{margin-top:1.5rem}}
")

(def footer "<footer>made with jolt</footer>")

(def katex
  (str "<link rel=\"stylesheet\" href=\"https://cdn.jsdelivr.net/npm/katex@0.16.10/dist/katex.min.css\">"
       "<script defer src=\"https://cdn.jsdelivr.net/npm/katex@0.16.10/dist/katex.min.js\"></script>"
       "<script defer src=\"https://cdn.jsdelivr.net/npm/katex@0.16.10/dist/contrib/auto-render.min.js\" "
       "onload=\"renderMathInElement(document.body,{delimiters:[{left:'$$',right:'$$',display:true},{left:'$',right:'$',display:false}]})\"></script>"))

(def sse-js
  "<script>new EventSource('/events').onmessage=function(e){if(e.data==='reload')location.reload()};</script>")

(defn page [title cells-html live?]
  (str "<!doctype html><html><head><meta charset=\"utf-8\">"
       "<meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">"
       "<title>" (escape title) "</title>"
       "<style>" css "</style>" katex
       "</head><body><main>" cells-html "</main>" footer
       (if live? sse-js "")
       "</body></html>"))

(defn render-cells
  "The cells of the notebook at path, rendered: an HTML string for <main>.
  Each code cell's result is cached under its text and the keys of the earlier
  cells it depends on, so a save re-runs only changed cells and what follows
  from them. Every render starts in user; an ns cell always runs, and every
  later cell depends on it."
  [path]
  (when-not (find-ns 'user) (binding [*ns* (create-ns 'user)] (refer-clojure)))
  (binding [*ns* (find-ns 'user)]
    (loop [cs (parse (slurp path)), priors [], acc []]
      (if (empty? cs)
        (str/join "" acc)
        (let [c (first cs)
              text (:text c)]
          (if (= (:kind c) :md)
            (recur (rest cs) priors (conj acc (render-md c)))
            (let [{:keys [defs refs]} (cell-analyze text)
                  rname (simple-def-name text)
                  ns? (ns-cell? text)
                  dep-keys (->> priors
                                (filter (fn [p] (or (:ns? p) (some #(contains? (:defs p) %) refs))))
                                (mapv :key))
                  k (cell-key text dep-keys)
                  cached (@eval-cache k)
                  ev (fn [] (let [res (eval-cell text)]
                              (swap! eval-cache assoc k res)
                              res))
                  r (cond
                      ns? (ev)
                      ;; a failed def has no value to replay: run it again
                      (and cached rname (not (:error cached)))
                      (do (replay-def! rname (:value cached)) cached)
                      (seq defs) (ev)
                      cached cached
                      :else (ev))]
              (recur (rest cs)
                     (conj priors {:defs defs :key k :ns? ns?})
                     (conj acc (render-code c r))))))))))

(defn render-file [path live?] (page path (render-cells path) live?))

(defn build [path out] (spit out (render-file path false)) out)

;; ── live server ──
;; One thread per request; the main thread watches files, renders, and tells
;; the pages listening on /events to reload.

(defn respond [out status ctype body]
  (let [bytes (.getBytes ^String body "UTF-8")]
    (.write out (.getBytes (str "HTTP/1.1 " status
                                "\r\nContent-Type: " ctype
                                "\r\nContent-Length: " (alength bytes)
                                "\r\nConnection: close\r\n\r\n")))
    (.write out bytes)
    (.flush out)))

(defn handle
  "Serve one connection; an /events client stays open in the clients atom."
  [sock html clients]
  (try
    (let [line (or (.readLine (io/reader (.getInputStream sock))) "")
          path (second (re-find #"^GET (\S+)" line))
          out (.getOutputStream sock)]
      (if (= path "/events")
        (do (.write out (.getBytes (str "HTTP/1.1 200 OK\r\nContent-Type: text/event-stream"
                                        "\r\nCache-Control: no-cache\r\nConnection: keep-alive"
                                        "\r\n\r\nretry: 500\n\n")))
            (.flush out)
            (swap! clients conj sock))
        (do (if (= path "/")
              (respond out "200 OK" "text/html; charset=utf-8" @html)
              (respond out "404 Not Found" "text/plain" "not found"))
            (.close sock))))
    (catch Throwable _ (try (.close sock) (catch Throwable _ nil)))))

(defn broadcast! [clients]
  (doseq [sock @clients]
    (try (let [out (.getOutputStream sock)]
           (.write out (.getBytes "data: reload\n\n"))
           (.flush out))
         (catch Throwable _
           (swap! clients disj sock)
           (try (.close sock) (catch Throwable _ nil))))))

(defn render-safe [path old-html]
  (try (render-file path true)
       (catch Throwable e
         (println "notebook: render failed:" (or (ex-message e) (str e)))
         old-html)))

(defn walk
  "All .clj files under dir, recursive; skips dot-directories."
  [dir]
  (mapcat (fn [f]
            (let [n (.getName f)]
              (cond (str/starts-with? n ".") []
                    (.isDirectory f) (walk (.getPath f))
                    (str/ends-with? n ".clj") [(.getPath f)]
                    :else [])))
          (.listFiles (io/file dir))))

(defn snapshot
  "Map of path → mtime of the notebook, or of every .clj under a directory.
  A file that is missing mid-save is left out."
  [path]
  (into {} (for [p (if (.isDirectory (io/file path)) (walk path) [path])
                 :let [t (.lastModified (io/file p))]
                 :when (pos? t)]
             [p t])))

(defn changed
  "Some path that is new or has a different mtime than in old, else nil."
  [old new]
  (some (fn [[p t]] (when (not= t (get old p)) p)) new))

(defn newest [snap] (first (last (sort-by val snap))))

(defn serve
  "Serve a notebook file, or a directory: there, saving any .clj in the tree
  switches the view to it. Never returns."
  ([path] (serve path 7879))
  ([path port]
   (let [srv (ServerSocket. port 50 (InetAddress/getByName "127.0.0.1"))
         html (atom (page path "<p>no .clj files here yet — save one and it will appear.</p>" true))
         clients (atom #{})
         show (fn [p] (reset! html (render-safe p @html)))
         snap (snapshot path)
         cur (newest snap)]
     (println (str "notebook: " path " → http://127.0.0.1:" port "  (ctrl-c to stop)"))
     (when cur (show cur))
     (future (while true (let [sock (.accept srv)] (future (handle sock html clients)))))
     (loop [snap snap cur cur]
       (Thread/sleep 250)
       (let [now (snapshot path)
             p (changed snap now)]
         (when p
           (when (not= p cur) (println (str "notebook: showing " p)))
           (show p)
           (broadcast! clients))
         (recur (merge snap now) (or p cur)))))))

;; ── CLI ──

(defn parse-args [args]
  (loop [as (seq args) m {}]
    (if-let [a (first as)]
      (if (= a "-o")
        (recur (nnext as) (assoc m :out (second as)))
        (recur (next as) (assoc m (if (:file m) :port :file) a)))
      m)))

(defn -main [& args]
  (let [{:keys [file port out]} (parse-args args)]
    (cond
      (nil? file) (println "usage: jolt run -m notebook <file.clj | dir> [port]\n       jolt run -m notebook <file.clj> -o out.html")
      (not (.exists (io/file file))) (println "notebook: no such file:" file)
      out (do (println "notebook: wrote" (build file out)) (shutdown-agents))
      :else (serve file (or (some-> port parse-long) 7879)))))
