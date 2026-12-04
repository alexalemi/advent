(ns nrepl-uuid
  "nREPL middleware for jolt: session ids that are UUIDs. jolt's own ids look
  like \"jolt-1\", and Conjure reads the first 8 characters as hex and fails.
  Enabled by :nrepl/middleware in deps.edn."
  (:require [jolt.nrepl :as nrepl]))

(defn uuid-sessions [handler]
  (alter-var-root #'nrepl/new-session (constantly #(str (random-uuid))))
  handler)
