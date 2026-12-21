# 0012. Checks go on after one has failed

Accepted · 2026-12-21 · #7

## Decision

In `checks`, a `check` that fails does not stop the others, and the exit code tells at the end. Only
`passed` opens what a check gave.

## Why

- A run of CI shows all that is wrong, not only the first
- A step cannot take the result of a check that failed

## Cost

- What is written before `passed` is done, also when the check is skipped there
- To forget a `passed` whose value is not used is no type error. `deploy` takes a `Proof` for that
  reason (0014)
