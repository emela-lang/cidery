# 0005. Standard output has only the result

Accepted · 2026-12-20 · ff2bc39, 4368941, #5

## Decision

What happens on the way goes to standard error, with a line for each thing that is made. Colors and
spinners are only for a terminal.

## Why

- `$(emela run src/bundle.emel)` is the path of the bundle
- Each line makes sense by itself, so steps that run at the same time may write in any order

## Cost

- After Ctrl-C the last spinners stay on the screen
