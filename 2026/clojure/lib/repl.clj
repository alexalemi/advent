(ns repl
  "A line-editing REPL for jolt, after Clove's: multi-line entry, vi or emacs
  keys, auto-pairing, highlighting, arglist hints, completion, history.

      jolt run -m repl

  Enter runs a complete form and otherwise opens an indented line; Alt-Enter or
  Ctrl-J always add a line. Tab completes, Ctrl-R searches history, Ctrl-C
  clears the entry (or interrupts an evaluation), Ctrl-D leaves.
  vi keys when JOLT_EDIT_MODE=vi, or ~/.inputrc says `set editing-mode vi`.
  History is kept in ~/.jolt_edit_history (or JOLT_EDIT_HISTORY)."
  (:require [clojure.java.io :as io]
            [clojure.repl]
            [clojure.string :as str]
            [jolt.ffi :as ffi]))


;;; Terminal (libc, through jolt.ffi)

(ffi/defcfn c-tcgetattr "tcgetattr" [:int :pointer] :int)
(ffi/defcfn c-tcsetattr "tcsetattr" [:int :int :pointer] :int)
(ffi/defcfn c-cfmakeraw "cfmakeraw" [:pointer] :void)
(ffi/defcfn c-ioctl "ioctl" [:int :ulong :& :pointer] :int)
(ffi/defcfn c-poll "poll" [:pointer :ulong :int] :int :blocking)
(ffi/defcfn c-read "read" [:int :pointer :size_t] :ssize_t :blocking)

(def mac? (str/includes? (str (System/getProperty "os.name")) "Mac"))
(def cooked (delay (ffi/alloc 256)))
(def raw (delay (ffi/alloc 256)))
(def iobuf (delay (ffi/alloc 64)))

(defn raw-mode!
  "Enter raw mode; false when stdin is not a terminal. Output processing stays
  on, so a background thread's newlines still return the carriage."
  []
  (when (zero? (c-tcgetattr 0 @cooked))
    (doseq [i (range 256)] (ffi/write @raw :uint8 (ffi/read @cooked :uint8 i) i))
    (c-cfmakeraw @raw)
    (let [[off n] (if mac? [8 8] [4 4])]
      (doseq [i (range off (+ off n))]
        (ffi/write @raw :uint8 (ffi/read @cooked :uint8 i) i)))
    (zero? (c-tcsetattr 0 1 @raw))))
(defn cooked-mode! [] (c-tcsetattr 0 1 @cooked))

(defn columns []
  (let [r (c-ioctl 1 (if mac? 0x40087468 0x5413) @iobuf)
        c (if (zero? r) (ffi/read @iobuf :uint16 2) 0)]
    (if (pos? c) c 80)))

(defn pending? [ms]
  (ffi/write @iobuf :int32 0 0)
  (ffi/write @iobuf :int16 1 4)
  (ffi/write @iobuf :int16 0 6)
  (pos? (c-poll @iobuf 1 ms)))

(defn read-byte []
  (loop []
    (let [n (c-read 0 @iobuf 1)]
      (cond (= n 1) (ffi/read @iobuf :uint8 0)
            (and (neg? n) (= 4 (ffi/errno))) (recur)   ; EINTR
            :else nil))))

(defn out! [& xs] (print (apply str xs)) (flush))


;;; Keys: a char for typed text, a keyword for everything else

(defn utf8-char [b]
  (let [n (cond (< b 0x80) 0 (< b 0xE0) 1 (< b 0xF0) 2 :else 3)
        bs (into [b] (repeatedly n #(or (read-byte) 63)))]
    (first (String. (byte-array (map unchecked-byte bs)) "UTF-8"))))

(def csi {"A" :up "B" :down "C" :right "D" :left "H" :home "F" :end
          "1~" :home "7~" :home "4~" :end "8~" :end "3~" :del "5~" :pgup "6~" :pgdn
          "1;5D" :word-left "1;3D" :word-left "1;5C" :word-right "1;3C" :word-right
          "200~" :paste})

(def queue "Keys to replay before reading more." (atom []))
(def recording "Keys of the change being made, for vi's dot, or nil." (atom nil))

(defn read-escape [vi?]
  (if-not (pending? 30)
    :esc
    (let [b (read-byte) c (if b (char b) nil)]
      (cond
        (nil? b) :eof
        (#{\[ \O} c) (loop [s ""]
                       (let [d (read-byte)]
                         (cond (nil? d) :none
                               (or (= c \O) (<= 0x40 d 0x7e)) (get csi (str s (char d)) :none)
                               :else (recur (str s (char d))))))
        (#{\return \newline} c) :alt-enter
        ;; Esc typed quickly before a command key is still Esc, then that key
        vi? (do (swap! queue conj (if (= b 27) :esc (utf8-char b))) :esc)
        :else (get {\b :word-left \f :word-right \d :kill-word
                    (char 127) :kill-back (char 8) :kill-back} c :none)))))

(def control {1 :home 2 :left 3 :interrupt 4 :ctrl-d 5 :end 6 :right 7 :abort 8 :bs
              9 :tab 10 :newline 11 :kill-line 12 :clear 13 :enter 14 :down 16 :up
              18 :ctrl-r 21 :kill-start 23 :kill-space 25 :yank 31 :undo 127 :bs})

(defn key! [vi?]
  (let [k (if-let [q (seq @queue)]
            (do (reset! queue (vec (rest q))) (first q))
            (let [b (read-byte)]
              (cond (nil? b) :eof
                    (= b 27) (read-escape vi?)
                    (or (< b 32) (= b 127)) (get control b :none)
                    :else (utf8-char b))))]
    (when @recording (swap! recording conj k))
    k))

(defn read-paste []
  (let [end (map int "\u001b[201~")]
    (loop [bs []]
      (let [b (read-byte)
            bs (if b (conj bs b) bs)
            done? (and (>= (count bs) 6) (= end (subvec bs (- (count bs) 6))))]
        (if (or (nil? b) done?)
          (-> (String. (byte-array (map unchecked-byte (if done? (subvec bs 0 (- (count bs) 6)) bs))) "UTF-8")
              (str/replace "\r\n" "\n") (str/replace "\r" "\n"))
          (recur bs))))))


;;; Text

(def closer {\( \) \[ \] \{ \} \" \"})
(def openers #{\( \[ \{})
(def closers #{\) \] \}})
(defn at [s i] (when (< -1 i (count s)) (nth s i)))
(defn digit? [c] (and (char? c) (<= 48 (int c) 57)))
(defn space? [c] (contains? #{\space \newline \tab \return} c))
(defn sym-char? [c]
  (and (char? c) (or (Character/isLetterOrDigit c) (some? (str/index-of "*+!-_?/.<>=&%$#':|" (str c))))))

(defn scan
  "Lexical state after the first n chars: :in is :string, :comment or nil, and
  :opens holds the indices of the brackets still open."
  [s n]
  (loop [i 0 in nil opens []]
    (if (>= i n)
      {:in in :opens opens}
      (let [c (nth s i)]
        (case in
          :comment (recur (inc i) (when-not (= c \newline) :comment) opens)
          :string (cond (= c \\) (recur (+ i 2) in opens)
                        (= c \") (recur (inc i) nil opens)
                        :else (recur (inc i) in opens))
          (cond (= c \\) (recur (+ i 2) nil opens)
                (= c \") (recur (inc i) :string opens)
                (= c \;) (recur (inc i) :comment opens)
                (openers c) (recur (inc i) nil (conj opens i))
                (closers c) (recur (inc i) nil (if (seq opens) (pop opens) opens))
                :else (recur (inc i) nil opens)))))))

(defn complete? [s] (let [{:keys [in opens]} (scan s (count s))] (and (not= in :string) (empty? opens))))

(defn match
  "{:at index-of-partner-or-nil :bad mismatched?} for the bracket at i, or nil
  when i is not a bracket in code or is still open."
  [s target]
  (loop [i 0 in nil stack ()]
    (when (< i (count s))
      (let [c (nth s i)]
        (case in
          :comment (recur (inc i) (when-not (= c \newline) :comment) stack)
          :string (cond (= c \\) (recur (+ i 2) in stack)
                        (= c \") (recur (inc i) nil stack)
                        :else (recur (inc i) in stack))
          (cond (= c \\) (recur (+ i 2) nil stack)
                (= c \") (recur (inc i) :string stack)
                (= c \;) (recur (inc i) :comment stack)
                (openers c) (recur (inc i) nil (conj stack i))
                (closers c) (let [o (first stack)]
                              (cond (and (nil? o) (= i target)) {:at nil :bad true}
                                    (nil? o) (recur (inc i) nil stack)
                                    (= o target) {:at i :bad (not= c (closer (nth s o)))}
                                    (= i target) {:at o :bad (not= c (closer (nth s o)))}
                                    :else (recur (inc i) nil (rest stack))))
                :else (recur (inc i) nil stack)))))))

(defn bol [s i] (if (and (pos? i) (not= \newline (at s (dec i)))) (recur s (dec i)) i))
(defn eol [s i] (if (and (< i (count s)) (not= \newline (at s i))) (recur s (inc i)) i))
(defn col [s i] (- i (bol s i)))
(defn at-col [s start c] (min (+ start c) (eol s start)))
(defn skip [pred s i] (if (and (< i (count s)) (pred (at s i))) (recur pred s (inc i)) i))
(defn skip-back [pred s i] (if (and (pos? i) (pred (at s (dec i)))) (recur pred s (dec i)) i))

(defn klass [c big]
  (cond (or (nil? c) (space? c)) 0
        big 1
        (and (sym-char? c) (not= c \|)) 1
        :else 2))
(defn word-fwd [s i big]
  (let [k (klass (at s i) big)
        i (if (pos? k) (skip #(= k (klass % big)) s i) i)]
    (skip space? s i)))
(defn word-end [s i big]
  (let [i (skip space? s (min (count s) (inc i)))
        k (klass (at s i) big)]
    (if (>= i (count s)) (max 0 (dec (count s))) (dec (skip #(= k (klass % big)) s i)))))
(defn word-back [s i big]
  (let [i (skip-back space? s i)
        k (klass (at s (dec i)) big)]
    (skip-back #(= k (klass % big)) s i)))


;;; Editing: st is {:text :pos :undo :redo :yank ...}

(defn save [st] (-> st (update :undo conj [(:text st) (:pos st)]) (assoc :redo [])))
(defn ins [{:keys [text pos] :as st} x]
  (assoc st :text (str (subs text 0 pos) x (subs text pos)) :pos (+ pos (count (str x)))))
(defn del [{:keys [text pos] :as st} a b]
  (assoc st :text (str (subs text 0 a) (subs text b))
         :pos (cond (>= pos b) (- pos (- b a)) (> pos a) a :else pos)))
(defn set-text [st s] (assoc st :text s :pos (count s)))
(defn swap-undo [{:keys [text pos] :as st} from to]
  (if-let [[t p] (peek (from st))]
    (-> st (update from pop) (update to conj [text pos]) (assoc :text t :pos p))
    st))
(defn undo [st] (swap-undo st :undo :redo))
(defn redo [st] (swap-undo st :redo :undo))
(defn set-yank [st a b] (assoc st :yank {:s (subs (:text st) a b) :lines false}))
(defn kill [st a b] (if (< a b) (-> st (set-yank a b) save (del a b)) st))
(defn in-code? [{:keys [text pos]}] (nil? (:in (scan text pos))))

(defn type-char [{:keys [text pos] :as st} c]
  (let [next (at text pos)
        in (:in (scan text pos))
        escaped? (and (= \\ (at text (dec pos))) (nil? in))
        room? (or (nil? next) (space? next) (closers next))
        pair #(update (ins st (str c (closer c))) :pos dec)]
    (cond
      escaped? (ins st c)
      (and (closers c) (= c next) (nil? in)) (update st :pos inc)
      (and (= c \") (= in :string) (= next \") (not= \\ (at text (dec pos)))) (update st :pos inc)
      (and (= c \") (nil? in) room?) (pair)
      (and (openers c) (nil? in) room?) (pair)
      :else (ins st c))))

(defn backspace [{:keys [text pos] :as st}]
  (let [a (at text (dec pos))]
    (cond (zero? pos) st
          (and (closer a) (= (closer a) (at text pos)) (not= \\ (at text (- pos 2))))
          (del st (dec pos) (inc pos))
          :else (del st (dec pos) pos))))

(defn newline-indent [{:keys [text pos] :as st}]
  (let [{:keys [in opens]} (scan text pos)
        o (peek opens)
        n (if (and o (not= in :string)) (+ (col text o) (if (= \( (nth text o)) 2 1)) 0)]
    (ins st (apply str "\n" (repeat n \space)))))

(defn history-move [st dir]
  (let [{:keys [hist hidx text live]} st
        n (+ hidx dir)]
    (if (<= 0 n (count hist))
      (let [live (if (= hidx (count hist)) text live)
            st (-> st (assoc :hidx n :live live) (set-text (get hist n (or live ""))))]
        (if (:normal st) (assoc st :pos 0) st))
      st)))

(defn vertical [{:keys [text pos] :as st} dir]
  (let [b (bol text pos) e (eol text pos) c (col text pos)]
    (cond (and (neg? dir) (zero? b)) (history-move st -1)
          (neg? dir) (assoc st :pos (at-col text (bol text (dec b)) c))
          (>= e (count text)) (history-move st 1)
          :else (assoc st :pos (at-col text (inc e) c)))))


;;; vi normal mode

(defn clamp [{:keys [text pos] :as st}]
  (let [b (bol text pos) e (eol text pos)]
    (if (and (>= pos e) (> pos b)) (assoc st :pos (dec e)) st)))
(defn to-insert [st] (out! "\u001b[6 q") (assoc st :normal false :typing false))
(defn to-normal [{:keys [text pos] :as st}]
  (out! "\u001b[2 q")
  (clamp (assoc st :normal true :pos (if (> pos (bol text pos)) (dec pos) pos))))

(defn text-object
  "[a b) of the i/a text object of this kind around the cursor, or nil."
  [{:keys [text pos]} around? kind]
  (cond
    (#{\w \W} kind)
    (when (< pos (count text))
      (let [big (= kind \W)
            k (klass (at text pos) big)
            same? #(and (= k (klass % big)) (not= % \newline))
            a (skip-back same? text pos) b (skip same? text pos)
            b2 (skip #{\space \tab} text b)]
        (cond (not around?) [a b]
              (> b2 b) [a b2]
              :else [(skip-back #{\space \tab} text a) b])))

    (= kind \")
    (let [quote? #(and (= \" (at text %)) (not= \\ (at text (dec %))))
          open (if (= :string (:in (scan text pos)))
                 (first (filter quote? (range (dec pos) -1 -1)))
                 (when (= \" (at text pos)) pos))
          close (when open (first (filter quote? (range (inc open) (count text)))))]
      (when close (if around? [open (inc close)] [(inc open) close])))

    :else
    (when-let [open ({\b \( \( \( \) \( \[ \[ \] \[ \B \{ \{ \{ \} \{} kind)]
      (let [upto (if (= open (at text pos)) (inc pos) pos)
            o (last (filter #(= open (nth text %)) (:opens (scan text upto))))
            c (when o (:at (match text o)))]
        (when c (if around? [o (inc c)] [(inc o) c]))))))

(defn find-char [text p kind c again?]
  (let [b (bol text p) e (eol text p)
        off (if again? 2 1)]
    (case kind
      \f (first (filter #(= c (nth text %)) (range (inc p) e)))
      \t (some-> (first (filter #(= c (nth text %)) (range (+ p off) e))) dec)
      \F (first (filter #(= c (nth text %)) (range (dec p) (dec b) -1)))
      \T (some-> (first (filter #(= c (nth text %)) (range (- p off) (dec b) -1))) inc))))

(def last-find (atom nil))

(defn motion1
  "One step of motion k from p: [to inclusive? linewise?], or nil."
  [text p k find]
  (case k
    (\h :left :bs) [(if (> p (bol text p)) (dec p) p)]
    (\l :right \space) [(if (< p (eol text p)) (inc p) p)]
    (\w \W) [(word-fwd text p (= k \W))]
    (\b \B) [(word-back text p (= k \B))]
    (\e \E) [(word-end text p (= k \E)) true]
    (\0 :home) [(bol text p)]
    \^ [(skip #{\space \tab} text (bol text p))]
    (\$ :end) (let [b (bol text p) e (eol text p)] [(if (> e b) (dec e) e) (> e b)])
    (\j :down) (let [e (eol text p)]
                 (when (< e (count text)) [(at-col text (inc e) (col text p)) false true]))
    (\k :up) (let [b (bol text p)]
               (when (pos? b) [(at-col text (bol text (dec b)) (col text p)) false true]))
    \G [(bol text (count text)) false true]
    \% (let [i (first (filter #(or (openers (nth text %)) (closers (nth text %))) (range p (eol text p))))
             m (when i (:at (match text i)))]
         (when m [m true]))
    (\f \F \t \T \; \,) (when-let [[kind c again?] find]
                          (when-let [to (find-char text p kind c again?)]
                            [to (boolean (#{\f \t} kind))]))
    nil))

(defn motion [{:keys [text pos]} k n]
  (let [find (case k
               (\f \F \t \T) (let [c (key! true)] (reset! last-find [k c]) [k c false])
               \; (some-> @last-find (conj true))
               \, (when-let [[fk c] @last-find] [({\f \F \F \f \t \T \T \t} fk) c true])
               nil)]
    (loop [i 0 p pos r nil]
      (if (= i n)
        r
        (if-let [[to :as step] (motion1 text p k (when find (if (pos? i) (assoc find 2 true) find)))]
          (recur (inc i) to step)
          (when (#{\j \k :up :down} k) r))))))

(defn apply-op [{:keys [text] :as st} op a b lines?]
  (let [[a b] (sort [a b])]
    (if lines?
      (let [la (bol text a) lb (eol text b)
            st (assoc st :yank {:s (subs text la lb) :lines true})]
        (case op
          \y (assoc st :pos la)
          \c (-> (save st) (del la lb) (assoc :pos la) to-insert)
          \d (let [more? (< lb (count text))
                   ra (if (and (not more?) (pos? la)) (dec la) la)
                   rb (if more? (inc lb) lb)
                   st (del (save st) ra rb)]
               (assoc st :pos (if more? ra (bol (:text st) (count (:text st))))))))
      (let [st (set-yank st a b)]
        (case op
          \y (assoc st :pos a)
          \d (-> (save st) (del a b) (assoc :pos a))
          \c (-> (save st) (del a b) (assoc :pos a) to-insert))))))

(defn put [{:keys [yank text pos] :as st} after? n]
  (let [s (:s yank)]
    (cond
      (nil? s) st
      (:lines yank) (let [body (str/join "\n" (repeat n s))
                          p (if after? (eol text pos) (bol text pos))
                          st (ins (assoc (save st) :pos p) (if after? (str "\n" body) (str body "\n")))]
                      (assoc st :pos (if after? (inc p) p)))
      :else (let [p (if (and after? (< pos (eol text pos))) (inc pos) pos)]
              (update (ins (assoc (save st) :pos p) (apply str (repeat n s))) :pos #(max 0 (dec %)))))))

(defn read-count
  "Reads digits from key k on: [count-or-nil first-other-key]."
  [k]
  (loop [k k n nil]
    (if (or (and (digit? k) (not= k \0)) (and n (= k \0)))
      (recur (key! true) (+ (* 10 (or n 0)) (- (int k) 48)))
      [n k])))

(defn operate [{:keys [text pos] :as st} op n]
  (let [[n2 k] (read-count (key! true))
        n (* n (or n2 1))
        done #(if (:normal %) (clamp %) %)]
    (cond
      (= k op) (let [b (nth (iterate #(let [e (eol text %)] (if (< e (count text)) (inc e) %)) pos) (dec n))]
                 (done (apply-op st op pos b true)))
      (#{\i \a} k) (if-let [[a b] (text-object st (= k \a) (key! true))]
                     (done (apply-op st op a b false))
                     st)
      (= k \g) (if (= \g (key! true)) (done (apply-op st op 0 pos true)) st)
      ;; cw changes to the end of the word, like ce, but keeps a 1-char word
      (and (= op \c) (#{\w \W} k) (pos? (klass (at text pos) true)))
      (let [big (= k \W)
            kl (klass (at text pos) big)
            e (dec (skip #(= kl (klass % big)) text pos))
            e (nth (iterate #(word-end text % big) e) (dec n))]
        (apply-op st op pos (inc e) false))
      :else
      (if-let [[to incl? lines?] (motion st k n)]
        (let [[a b] (sort [pos to])
              b (if (and incl? (or (>= to pos) (= k \%))) (min (count text) (inc b)) b)
              ;; dw on the last word of a line stops at the line's end
              b (if (and (#{\w \W} k) (not lines?)) (min b (eol text a)) b)]
          (done (apply-op st op a b lines?)))
        st))))

(defn toggle-case [c]
  (if (Character/isUpperCase c) (Character/toLowerCase c) (Character/toUpperCase c)))
(defn replace-range [st a b f]
  (let [t (:text st)]
    (assoc st :text (str (subs t 0 a) (apply str (map f (subs t a b))) (subs t b)))))

(defn join-line [{:keys [text pos] :as st}]
  (let [e (eol text pos)]
    (if (>= e (count text))
      st
      (let [st (del st e (skip #{\space} text (inc e)))
            t (:text st)
            st (assoc st :pos e)]
        (if (or (zero? e) (= \space (at t (dec e))) (closers (at t e)) (nil? (at t e)))
          st
          (assoc (ins st " ") :pos e))))))

(def last-change (atom []))

(defn normal-key [st k]
  (let [[c k] (read-count k)
        n (or c 1)
        {:keys [text pos]} st
        b (bol text pos) e (eol text pos)]
    (case k
      \i (to-insert (save st))
      \a (to-insert (assoc (save st) :pos (min e (inc pos))))
      \I (to-insert (assoc (save st) :pos (skip #{\space} text b)))
      \A (to-insert (assoc (save st) :pos e))
      \o (to-insert (newline-indent (assoc (save st) :pos e)))
      \O (let [ind (apply str (repeat (- (skip #{\space} text b) b) \space))]
           (-> (save st) (assoc :pos b) (ins (str ind "\n")) (assoc :pos (+ b (count ind))) to-insert))
      (\x :del) (clamp (kill st pos (min e (+ pos n))))
      \X (kill st (max b (- pos n)) pos)
      \s (apply-op st \c pos (min e (+ pos n)) false)
      \S (apply-op st \c pos pos true)
      \D (clamp (kill st pos e))
      \C (apply-op st \c pos e false)
      \Y (apply-op st \y pos pos true)
      \p (put st true n)
      \P (put st false n)
      \u (clamp (nth (iterate undo st) n))
      :ctrl-r (clamp (nth (iterate redo st) n))
      \r (let [c (key! true)]
           (if (and (char? c) (<= (+ pos n) e))
             (assoc (replace-range (save st) pos (+ pos n) (constantly c)) :pos (+ pos n -1))
             st))
      \~ (let [to (min e (+ pos n))]
           (clamp (assoc (replace-range (save st) pos to toggle-case) :pos to)))
      \J (nth (iterate join-line (save st)) (max 1 (dec n)))
      \g (if (= \g (key! true)) (assoc st :pos 0) st)
      \. (do (swap! queue into @last-change) st)
      (\d \c \y) (operate st k n)
      (\j :down) (clamp (nth (iterate #(vertical % 1) st) n))
      (\k :up) (clamp (nth (iterate #(vertical % -1) st) n))
      (if-let [[to] (motion st k n)] (clamp (assoc st :pos to)) st))))


;;; Docs and completion

(def special-args
  '{def ([name init?]) if ([test then else?]) do ([& body]) quote ([form]) var ([sym])
    recur ([& args]) throw ([ex]) try ([& body]) new ([class & args]) set! ([place value])
    let ([bindings & body]) loop ([bindings & body]) fn ([name? [params*] & body])})

(defn arglists [token]
  (try (let [s (symbol token)]
         (or (:arglists (meta (ns-resolve *ns* s))) (special-args s)))
       (catch Throwable _ nil)))

(defn hint [{:keys [text pos]}]
  (let [{:keys [in opens]} (scan text pos)
        o (peek opens)]
    (when (and o (nil? in) (= \( (nth text o)))
      (let [a (inc o) b (skip sym-char? text a)]
        (when (and (< a b) (>= pos b) (not (digit? (at text a))) (not= \: (at text a)))
          (when-let [al (arglists (subs text a b))]
            (str/join " " (map pr-str al))))))))

(defn candidates [prefix]
  (let [[_ q] (re-matches #"(.+)/.*" prefix)
        names #(map str (keys %))
        n (when q (or (get (ns-aliases *ns*) (symbol q)) (find-ns (symbol q))))]
    (->> (cond n (map #(str q "/" %) (names (ns-publics n)))
               q []
               :else (concat (names (ns-map *ns*)) (names special-args)
                             (map #(str % "/") (keys (ns-aliases *ns*)))
                             (map #(str (ns-name %)) (all-ns))))
         (filter #(str/starts-with? % prefix))
         distinct sort vec)))

(defn common-prefix [xs]
  (reduce (fn [a b] (apply str (map first (take-while #(apply = %) (map vector a b))))) xs))


;;; Drawing

(defn style [code s] (str "\u001b[" code "m" s "\u001b[0m"))
;; jolt.host/term-char-width needs the terminal jolt itself opens, which some
;; TERMs (tmux-256color, xterm-256color) don't get, so measure here.
(defn char-width [c]
  (let [n (int c)]
    (cond (or (<= 0x300 n 0x36F) (<= 0x200B n 0x200F) (<= 0xFE00 n 0xFE0F)) 0
          (or (<= 0x1100 n 0x115F) (<= 0x2E80 n 0xA4CF) (<= 0xAC00 n 0xD7A3)
              (<= 0xF900 n 0xFAFF) (<= 0xFE30 n 0xFE6F) (<= 0xFF00 n 0xFF60)
              (<= 0x1F300 n 0x1FAFF) (<= 0x20000 n 0x3FFFD)) 2
          :else 1)))
(defn width [s] (reduce + 0 (map char-width s)))

(defn token
  "[end style] of the token of s at i."
  [s i]
  (let [c (nth s i) d (at s (inc i))]
    (cond
      (= c \;) [(eol s i) "2"]
      (= c \") [(loop [j (inc i)]
                  (cond (>= j (count s)) (count s)
                        (= \\ (nth s j)) (recur (+ j 2))
                        (= \" (nth s j)) (inc j)
                        :else (recur (inc j)))) "32"]
      (and (= c \\) d (not= d \newline)) [(skip #(Character/isLetterOrDigit ^char %) s (+ i 2)) "32"]
      (and (= c \:) (sym-char? d)) [(skip sym-char? s i) "36"]
      (or (digit? c) (and (#{\- \+} c) (digit? d))) [(skip sym-char? s i) "33"]
      (or (openers c) (closers c)) [(inc i) "2"]
      (sym-char? c) [(skip sym-char? s i) nil]
      :else [(inc i) nil])))

(defn highlight [s marks mark-style cont]
  (loop [i 0 out []]
    (if (>= i (count s))
      (apply str out)
      (let [[e st] (token s i)
            e (min e (count s))
            st (if (marks i) mark-style st)
            paint #(if (and st (seq %)) (style st %) %)]
        (recur e (conj out (str/join (str "\r\n" cont)
                                     (map paint (str/split (subs s i e) #"\n" -1)))))))))

(defn bracket-marks [{:keys [text pos normal]}]
  (let [i (cond (and normal (closers (at text pos))) pos
                (and (pos? pos) (closers (at text (dec pos)))) (dec pos)
                (openers (at text pos)) pos)
        m (when i (match text i))]
    (if m [(set (remove nil? [i (:at m)])) (if (:bad m) "7;31;1" "7;1")] [#{} nil])))

(defn draw
  "Redraw the entry over the last drawing; final? leaves the cursor below it."
  [{:keys [text pos prompt row] :as st} final?]
  (let [cols (columns)
        pw (width prompt)
        cont (style "2" (if (>= pw 5) (str (apply str (repeat (- pw 5) \space)) "...> ") (apply str (repeat pw \space))))
        [marks mstyle] (if final? [#{} nil] (bracket-marks st))
        pos (if final? (count text) pos)
        rows (fn [w] (inc (quot (max 0 (dec w)) cols)))
        line-widths (mapv #(+ pw (width %)) (str/split text #"\n" -1))
        line (count (filter #{\newline} (subs text 0 pos)))
        x (+ pw (width (subs text (bol text pos) pos)))
        above (reduce + (map rows (subvec line-widths 0 line)))
        total (reduce + (map rows line-widths))
        ;; just past a full row at the very end, the cursor needs a row of its own
        extra? (and (= pos (count text)) (pos? x) (zero? (mod x cols)))
        mid? (and (not extra?) (pos? x) (zero? (mod x cols)) (= x (line-widths line)))
        crow (+ above (if mid? (quot (dec x) cols) (quot x cols)))
        ccol (if mid? (dec cols) (mod x cols))
        end (if extra? total (dec total))
        h (when-not final? (hint st))
        used (mod (peek line-widths) cols)
        room (- cols used 3)
        up #(if (pos? %) (str "\u001b[" % "A") "")]
    (out! (up row) "\r\u001b[J" prompt (highlight text marks mstyle cont)
          (if (and h (pos? used) (> room 4))
            (style "2" (str "  " (if (<= (count h) room) h (str (subs h 0 (dec room)) "…"))))
            "")
          (if extra? "\r\n" "") "\r" (up (- end crow))
          (if (pos? ccol) (str "\u001b[" ccol "C") "")
          (if final? "\r\n" ""))
    (assoc st :row (if final? 0 crow))))


;;; The editor

(defn complete-key [{:keys [text pos] :as st}]
  (let [a (skip-back sym-char? text pos)
        prefix (subs text a pos)
        cs (when (seq prefix) (candidates prefix))]
    (cond
      (= a pos) (ins st "  ")
      (empty? cs) st
      :else
      (let [common (common-prefix cs)]
        (if (or (> (count common) (count prefix)) (= 1 (count cs)))
          (ins (save st) (subs common (count prefix)))
          (do (draw st true)
              (out! (str/join "  " (take 24 cs))
                    (if (> (count cs) 24) (str "  ...(" (count cs) " total)") "") "\r\n")
              (assoc st :row 0)))))))

(defn search
  "Ctrl-R: incremental search back through history."
  [{:keys [hist prompt] :as st0}]
  (loop [q "" start (dec (count hist)) row (:row st0)]
    (let [i (first (filter #(str/includes? (hist %) q) (range start -1 -1)))
          st (cond (and i (seq q)) (assoc (set-text st0 (hist i)) :hidx i)
                   (seq q) (set-text st0 "")
                   :else st0)
          st (draw (assoc st :row row :prompt (str "(reverse-i-search)`" q "': ")) false)
          k (key! (:vi st0))
          back (assoc st :prompt prompt)]
      (cond
        (= k :ctrl-r) (recur q (if (and i (pos? i)) (dec i) start) (:row st))
        (= k :bs) (recur (subs q 0 (max 0 (dec (count q)))) (dec (count hist)) (:row st))
        (char? k) (recur (str q k) (dec (count hist)) (:row st))
        (#{:abort :interrupt :eof} k) (assoc st0 :row (:row st))
        (= k :enter) (if (complete? (:text back)) (assoc back :done :accept) back)
        :else back))))

(defn insert-key [{:keys [text pos typing] :as st} k]
  (let [st (assoc st :typing false)
        n (count text)
        b (bol text pos) e (eol text pos)
        edit (fn [f] (assoc (f (if typing st (save st))) :typing true))]
    (if (char? k)
      (edit #(type-char % k))
      (case k
        :enter (if (complete? text) (assoc st :done :accept) (newline-indent (save st)))
        (:newline :alt-enter) (newline-indent (save st))
        :ctrl-d (cond (zero? n) (assoc st :done :eof)
                      (< pos n) (del (save st) pos (inc pos))
                      :else st)
        :interrupt (set-text (save st) "")
        :bs (edit backspace)
        :del (if (< pos n) (del (save st) pos (inc pos)) st)
        :home (assoc st :pos b)
        :end (assoc st :pos e)
        :left (assoc st :pos (max 0 (dec pos)))
        :right (assoc st :pos (min n (inc pos)))
        :kill-line (kill st pos (if (and (= e pos) (< e n)) (inc e) e))
        :kill-start (kill st b pos)
        :kill-space (kill st (word-back text pos true) pos)
        :kill-back (kill st (word-back text pos false) pos)
        :kill-word (kill st pos (skip sym-char? text (skip (complement sym-char?) text pos)))
        :yank (if-let [s (:s (:yank st))] (ins (save st) s) st)
        :undo (undo st)
        :word-left (assoc st :pos (word-back text pos false))
        :word-right (assoc st :pos (skip sym-char? text (skip (complement sym-char?) text pos)))
        :up (vertical st -1)
        :down (vertical st 1)
        :pgup (history-move st (- (:hidx st)))
        :pgdn (history-move st (- (count (:hist st)) (:hidx st)))
        :ctrl-r (search st)
        :tab (complete-key st)
        st))))

(defn vi-key [st k]
  (let [insert? (not (:normal st))]
    (cond
      (and insert? (= k :esc))
      (let [st (to-normal st)]
        (when @recording (reset! last-change @recording) (reset! recording nil))
        st)
      insert? (insert-key st k)
      (= k :esc) st
      (#{:enter :newline} k)
      (if (complete? (:text st))
        (assoc st :done :accept)
        (to-insert (newline-indent (assoc (save st) :pos (eol (:text st) (:pos st))))))
      (= k :ctrl-d) (if (empty? (:text st)) (assoc st :done :eof) st)
      (= k :interrupt) (to-insert (set-text (save st) ""))
      :else
      (do
        (when (or (digit? k) (some #{k} "dcxXsSrDCpPoOiaIAJ~")) (reset! recording [k]))
        (let [st (normal-key st k)
              cmd (first (drop-while digit? @recording))]
          (when (and (:normal st) @recording)
            (when (some #{cmd} "dcxXsSrDCpPoOiaIAJ~") (reset! last-change @recording))
            (reset! recording nil))
          (when-not (or (:normal st) (some #{cmd} "dcxXsSrDCpPoOiaIAJ~")) (reset! recording nil))
          st)))))

(defn read-entry
  "Read one entry: {:text s :yank y}, with a nil :text at end of input, or nil
  when stdin is not a terminal."
  [prompt hist vi? yank]
  (flush)
  (when (raw-mode!)
    (reset! queue [])
    (try
      (out! "\u001b[?2004h" (if vi? "\u001b[6 q" ""))
      (loop [st (draw {:text "" :pos 0 :undo [] :redo [] :yank yank :prompt prompt :row 0
                       :hist hist :hidx (count hist) :vi vi?} false)]
        (let [k (key! vi?)
              st (case k
                   :none st
                   :eof (assoc st :done :eof)
                   :paste (ins (save st) (read-paste))
                   :clear (do (out! "\u001b[2J\u001b[H") (assoc st :row 0))
                   (if vi? (vi-key st k) (insert-key st k)))
              st (draw st (boolean (:done st)))]
          (case (:done st)
            :accept {:text (:text st) :yank (:yank st)}
            :eof {:text nil}
            (recur st))))
      (finally
        (reset! recording nil)
        (out! "\u001b[?2004l" (if vi? "\u001b[0 q" ""))
        (cooked-mode!)))))

(defn read-plain
  "Read a complete form from a stdin that is not a terminal; nil at its end."
  []
  (loop [acc nil]
    (let [l (read-line)
          s (if acc (str acc "\n" l) l)]
      (cond (nil? l) acc
            (complete? s) s
            :else (recur s)))))


;;; Settings and history

(defn home [f] (io/file (or (System/getenv "HOME") ".") f))

(defn vi-mode? []
  (let [env (System/getenv "JOLT_EDIT_MODE")
        f (if-let [p (System/getenv "INPUTRC")] (io/file p) (home ".inputrc"))]
    (if (seq env)
      (contains? #{"vi" "vim"} env)
      (boolean
        (when (.exists f)
          (= "vi" (last (keep #(second (re-matches #"(?i)\s*set\s+editing-mode\s+(\S+)\s*" %))
                              (str/split-lines (slurp f))))))))))

(defn history-file []
  (if-let [p (System/getenv "JOLT_EDIT_HISTORY")] (io/file p) (home ".jolt_edit_history")))
(defn escape [s] (-> s (str/replace "\\" "\\\\") (str/replace "\n" "\\n")))
(defn unescape [s] (str/replace s #"\\(.)" (fn [[_ c]] (if (= c "n") "\n" c))))
(defn load-history []
  (let [f (history-file)]
    (if (.exists f) (mapv unescape (remove str/blank? (str/split-lines (slurp f)))) [])))
(defn remember [hist s]
  (if (or (str/blank? s) (= s (peek hist)))
    hist
    (do (try (spit (history-file) (str (escape s) "\n") :append true) (catch Throwable _ nil))
        (conj hist s))))


;;; The loop

(defn eval-entry
  "Evaluate an entry's forms, print the last value; Ctrl-C interrupts."
  [s]
  (let [token (jolt.host/make-interrupt)]
    (try
      (let [v (do (jolt.host/interrupt-on-sigint! token)
                  (try (jolt.host/run-interruptible token #(jolt.host/eval-string s))
                       (finally (jolt.host/interrupt-on-sigint! nil))))]
        (var-set #'*3 *2) (var-set #'*2 *1) (var-set #'*1 v)
        (println (pr-str v)))
      (catch Throwable e
        (var-set #'*e e)
        (println (str "error: " (if (jolt.host/interrupted? token)
                                  "Evaluation interrupted"
                                  (or (ex-message e) (pr-str e)))))
        (when-not (jolt.host/interrupted? token)
          (some-> (jolt.host/backtrace-string) print)))))
  (flush))

(defn -main [& _]
  (jolt.host/enable-trace!)
  (when-not (find-ns 'user) (binding [*ns* (create-ns 'user)] (refer-clojure)))
  (binding [*ns* (find-ns 'user) *1 nil *2 nil *3 nil *e nil]
    (refer 'clojure.repl :only '[doc source apropos dir pst find-doc])
    (let [vi? (vi-mode?)]
      (println (str "jolt " (jolt.host/jolt-version) ", " (if vi? "vi" "emacs") " keys. Ctrl-D to exit."))
      (loop [hist (load-history) yank nil]
        (let [{:keys [text yank]} (or (read-entry (str (ns-name *ns*) "=> ") hist vi? yank)
                                      {:text (read-plain)})]
          (cond
            (or (nil? text) (#{":repl/quit" ":exit"} (str/trim text))) nil
            (str/blank? text) (recur hist yank)
            :else (do (eval-entry text)
                      (recur (remember hist text) yank))))))))
