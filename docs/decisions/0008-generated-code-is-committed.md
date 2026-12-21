# 0008. Generated code goes to the project with `write_to`

Accepted · 2026-12-21 · 692310b, #4

## Decision

A pipeline of its own ends with `write_to`, and the code is committed. `write_to` removes only files
that it wrote, and writes nothing if it would touch another file or one that was changed by hand.

## Why

- The pipelines that build the app need no generator
- Work by hand is not lost

## Cost

- `.key` in the directory belongs in the repository
