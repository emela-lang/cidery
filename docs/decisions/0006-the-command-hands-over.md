# 0006. The command `cidery` builds a pipeline and becomes it

Accepted · 2026-12-20 · a7f1b1f, 9b198fe

## Decision

`cidery <name>` keeps a native executable of the pipeline, builds it again when something that it is
made of has changed, and replaces itself with it (`exec`).

## Why

- The terminal, standard input, signals and the exit code are those of the pipeline when it is
  started without `cidery`
- A pipeline that has not changed starts without the compiler

## Cost

- The first start of a pipeline waits for `emela` and `cc`
