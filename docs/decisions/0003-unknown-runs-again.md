# 0003. A step runs again when not all that it reads is known

Accepted · 2026-12-20 · 417a01f, 9b198fe, ac734c7, #8

## Decision

A step is skipped only when its input, its command line, its tool and all else that it reads are
known and the same. Otherwise it runs.

## Why

- An old result is worse than a slow one

## Not taken

- Skipping by the inputs that were declared, and trusting that they are all

## Cost

- Vite, a bundler with `--config` and a `tool` with `Unknown` always run, until the pipeline names
  their files in `reads`
- Nothing checks `reads`. A file that is left out gives an old result
