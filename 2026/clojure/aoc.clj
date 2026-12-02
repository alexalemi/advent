(ns aoc
  (:require [clojure.string :as str]
            [clojure.data.priority-map :refer [priority-map]]
            [peg :as peg]))


;;; Utils

(defn power
  "x combined with itself n times (n > 0) by an associative op, in log n steps."
  [op x n]
  (cond (= n 1) x
        (even? n) (recur op (op x x) (quot n 2))
        :else (op x (power op x (dec n)))))
(defn bisect
  "The lowest value for which pred holds"
  ([pred lo] (bisect pred lo (first (filter pred (map #(+' lo %) (iterate #(*' 2 %) 1))))))
  ([pred lo hi] (if (>= lo hi) lo (let [m (+' lo (quot (- hi lo) 2))] (if (pred m) (recur pred lo m) (recur pred (inc m) hi))))))


;;; Parsing
(defn nums
  "Every integer in s"
  [s] (mapv (fn [[m neg]] (let [t (or neg m)] (or (parse-long t) (bigint t))))
            (re-seq #"(?:^|\W)(-\d+)|\d+" s)))
(defn words
  "The words of a line in order"
  [s] (vec (re-seq #"[A-Za-z]+" s)))
(defn tokens
  "Words and integers of s in order."
  [s] (mapv (fn [[m neg]] (let [t (or neg m)]
                            (if (re-matches #"-?\d+" t) (or (parse-long t) (bigint t)) t)))
            (re-seq #"(?:^|\W)(-\d+)\b|\w+" s)))
(defn digits
  "Digits of a string or number"
  [s] (mapv #(- (int %) 48) (filter #(Character/isDigit ^char %) (str s))))
(defn lines
  ([s] (str/split-lines s))
  ([f s] (mapv f (str/split-lines s))))
(defn blocks
  ([s] (mapv str/trim-newline (str/split s #"\r?\n(?:\r?\n)+")))
  ([f s] (mapv f (blocks s))))
(defn grid
  "Map of [row col] -> char"
  ([s] (grid identity s))
  ([f s] (into {} (for [[r l] (map-indexed vector (lines s)) [c ch] (map-indexed vector l)
                        :let [v (f ch)] :when (some? v)]
                       [[r c] v]))))
(defn where
  "Set of keys of m whose value passes pred."
  [pred m] (set (for [[k v] m :when (pred v)] k)))

;;; Iterations

(defn iterate-some
  "iterate until the first nil"
  [f x] (take-while some? (iterate #(some-> % f) x)))
(defn until-repeat
  ([xs] (until-repeat identity xs))
  ([id xs] (let [seen (volatile! (transient #{}))]
             (take-while #(let [k (id %)] (when-not (contains? @seen k) (vswap! seen conj! k))) xs))))
(defn cycle-of
  "[start length item] of the first repeat in xs, or nil"
  ([xs] (cycle-of identity xs))
  ([id xs] (loop [xs (seq xs) i 0 seen (transient {})]
              (when xs (let [k (id (first xs))]
                         (if-let [j (seen k)] [j (- i j) (first xs)]
                           (recur (next xs) (inc i) (assoc! seen k i))))))))


(defn fixed-point
  "Iterate f from x until a step changes nothing, as judged by (same? old new)."
  ([f x] (fixed-point = f x))
  ([same? f x] (let [y (f x)] (if (same? x y) x (recur same? f y)))))
(defn nth-state "nth of (iterate f x), skipping cycles" [f x n]
  (let [xs (iterate f x)
        [s len] (cycle-of (take (inc n) xs))]
    (nth xs (if s (+ s (mod (- n s) len)) n))))


;;; Points

(defn v+ [& vs] (apply mapv + vs))
(defn v* [& vs] (apply mapv * vs))
(defn v- [& vs] (apply mapv - vs))
(defn manhattan
  ([a] (reduce + (map abs a)))
  ([a b] (manhattan (v- a b))))
(def dirs4 [[-1 0] [0 1] [1 0] [0 -1]])
(def dirs8 (vec (for [r [-1 0 1] c [-1 0 1] :when (not= 0 r c)] [r c])))
(defn neighbors4 [p] (mapv #(v+ p %) dirs4))
(defn neighbors8 [p] (mapv #(v+ p %) dirs8))
(defn bounds "[[lo hi] ...] per axis" [ps]
  (apply mapv (fn [& xs] [(apply min xs) (apply max xs)]) ps))

(def north [-1 0])
(def south [1 0])
(def west [0 -1])
(def east [0 1])
(defn char->dir
  "Direction for one of ^v<> or UDLR, else nil."
  [c] ({\^ north
        \> east
        \< west
        \v south
        \U north
        \D south
        \L west
        \R east} c))


(defn turn-right [[row col]] [col (- row)])
(defn turn-left [[row col]] [(- col) row])

(defn show
  "Draw a map of [row col] -> char, or a collection of points as #, as a string."
  ([pts] (if (empty? pts) "" (show pts (bounds (if (map? pts) (keys pts) pts)))))
  ([pts bounds] (show pts bounds \.))
  ([pts [[ylo yhi] [xlo xhi]] default]
   (let [cell (if (map? pts)
                #(get pts % default)
                (let [pts (set pts)] #(if (pts %) \# default)))]
     (str/join "\n"
       (for [row (range ylo (inc yhi))]
         (apply str (for [col (range xlo (inc xhi))]
                      (cell [row col]))))))))


;;; Intervals
;; A range is [lo hi] including lo, not including hi
(defn intersect-range
  "The overlap of two ranges, or nil."
  [[xlo xhi] [ylo yhi]]
  (let [lo (max xlo ylo)
        hi (min xhi yhi)]
    (when (< lo hi) [lo hi])))
(defn merge-ranges
  "Sorted, non-overlapping ranges covering the same integers as rs; touching ranges join."
  [rs]
  (when (seq rs)
    (let [rs (sort-by first rs)]
      (loop [[lo hi] (first rs)
             out []
             rs (rest rs)]
        (if (seq rs)
          (let [[xlo xhi] (first rs)]
            (if (<= xlo hi)
              (recur [lo (max hi xhi)] out (rest rs))
              (recur [xlo xhi] (conj out [lo hi]) (rest rs))))
          (conj out [lo hi]))))))
(defn subtract-range
  "The parts of [a b) not in [c d), as a vector of 0, 1 or 2 ranges."
  [[a b] [c d]]
  (filterv (fn [[lo hi]] (< lo hi))
           [[a (min b c)]
            [(max a d) b]]))


;;; Search


(defn path-to
  "Nodes from the start to goal, or nil if goal was never reached."
  [parent goal]
  (when (contains? parent goal)
    (loop [n goal p ()] (if (nil? n) (vec p) (recur (parent n) (conj p n))))))
(defn bfs "{:dist :parent :goal}; nbrs: node -> nodes"
  ([nbrs start] (bfs nbrs start (constantly false)))
  ([nbrs start goal?]
   (loop [q (conj clojure.lang.PersistentQueue/EMPTY start)
          dist {start 0} parent {start nil}]
     (if-let [[x] (seq q)]
       (if (goal? x)
         {:dist dist :parent parent :goal x}
         (let [new (distinct (remove #(contains? dist %) (nbrs x)))
               d (inc (dist x))]
           (recur (into (pop q) new)
                  (into dist (map #(vector % d)) new)
                  (into parent (map #(vector % x)) new))))
       {:dist dist :parent parent :goal nil}))))
(defn components [nbrs nodes]
  (loop [left (set nodes) out []]
    (if-let [s (first left)]
      (let [c (set (keys (:dist (bfs nbrs s))))]
        (recur (reduce disj left c) (conj out c)))
      out)))
(defn a-star
  "{:cost :path :goal :dist :parent}; the first three are nil if no goal is reached.
  nbrs: node -> {node cost} or [[node cost] ...], costs >= 0.
  h: lower bound on the remaining cost, or nil to prune a dead end.
  With no goal?, a Dijkstra flood of everything reachable."
  ([nbrs start] (a-star nbrs start (constantly false)))
  ([nbrs start goal?] (a-star nbrs start goal? (constantly 0)))
  ([nbrs start goal? h]
   (loop [q (if-let [e (h start)] (priority-map start e) (priority-map))
          dist {start 0} parent {start nil}]
     (if-let [[x _] (peek q)]
       (if (goal? x)
         {:cost (dist x) :path (path-to parent x) :goal x :dist dist :parent parent}
         (let [d (dist x)
               [q dist parent]
               (reduce (fn [[q dist parent :as acc] [n c]]
                         (let [g (+ d c)]
                           (if (< g (get dist n ##Inf))
                             (if-let [e (h n)]
                               [(assoc q n (+ g e)) (assoc dist n g) (assoc parent n x)]
                               acc)
                             acc)))
                       [(pop q) dist parent] (nbrs x))]
           (recur q dist parent)))
       {:cost nil :path nil :goal nil :dist dist :parent parent}))))

;;; Misc

(defn md5 [^String s]
  (let [a (java.security.MessageDigest/getInstance "MD5")]
    (format "%032x" (BigInteger. 1 (.digest a (.getBytes s))))))

(defn map-vals
  "Apply f to every value of m."
  [f m] (update-vals m f))

(defn filter-keys
  "Entries of m whose key passes pred."
  [pred m] (into {} (filter (comp pred key)) m))

(defn sum [l] (reduce +' l))
(defn prod [l] (reduce *' l))

(defn seek
  "The first item satisfying a predicate"
  [pred xs] (first (filter pred xs)))

(defn count-where
  "Count elements that satisfy a predicate."
  [pred xs] (count (filter pred xs)))

(defn transpose [xs] (apply mapv vector xs))
