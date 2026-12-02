(ns p02
  (:require [clojure.string :as str]
            [aoc :as aoc]
            [judge :refer [test]]))


(def data-string (str/trim (slurp "../input/02.txt")))

(def states 
  {\r \o
   \o \y
   \y \g
   \g \b
   \b \v
   \v \r})
             

(def tests [["obbvb" 16]
            ["roygbv" 11]
            ["vbgyor" 30]
            ["vvvvvv" 35]])


(defn step
  "Return [n new-states] where n are the steps it takes."
  [waypoint state]
  (loop [n 1 state (states state)]
    (if (= waypoint state) n
      (recur (inc n) (states state)))))

(defn consume [steps]
  (loop [steps steps total 0 state \r]
    (if (empty? steps)
      total
      (recur (rest steps) 
             (+ total (step (first steps) state))
             (first steps)))))

(test (for [[in] tests] [in (consume in)]) tests)


(def ans1 (consume data-string))
(test ans1 3690)


(def weight 
  {\r 6
   \o 1
   \y 2
   \g 3
   \b 4
   \v 5})

(def tests2 [["rybryb" 32]
             ["vrvbvg" 33]
             ["groovyyoyo" 55]
             ["roygbvroygbvroygbv" 103]])


(defn rearrange [steps]
  (sort-by weight > steps))

(test (for [[in] tests2] [in (consume (rearrange in))]) tests2)

(def ans2 (consume (rearrange data-string)))
(test ans2 6115)


(defn -main []
  (println "Answer 1:" ans1)
  (println "Answer 2:" ans2))
