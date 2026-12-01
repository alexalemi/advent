;; # Advent of Code 2026 - Day 1
;; I'm excited for a new year!

(ns p01
  (:refer-clojure :exclude [test])
  (:require
        [clojure.string :as str]
        [judge :refer [test]]))

(def data-string (str/trim (slurp "../input/01.txt")))
(def test-string "57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76")

(defn process [s]
  (->> s
    (str/split-lines)
    (map parse-long)))

(def data (process data-string))
(def test-data (process test-string))

(defn top-three [how s]
  (->> s
    (frequencies)
    (sort-by second how)
    (take 3)
    (map first)
    (reduce * 1)))

(def part-1 (partial top-three <))
  
(test (part-1 test-data) 186276)

(def ans-1 (part-1 data))

;; ## Part 2


(def part-2 (partial top-three >))

(test (part-2 test-data) 193050)

(def ans-2 (part-2 data))

(defn -main []
  (println "Answer 1:" ans-1)
  (println "Answer 2:" ans-2))


