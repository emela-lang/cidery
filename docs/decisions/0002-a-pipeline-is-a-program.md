# 0002. A pipeline is a program, and a plan is the same program

Accepted · 2026-12-20 · 1deb2e2, 417a01f, 4368941

## Decision

One file is one pipeline, and its `main` is all of it. With the argument `plan` the same program
shows what it would do. Every program is started by `Runner`, which does the one or the other.

## Why

- There is no phase of configuration before the work, and a press cannot add a step by itself
- The tree of a plan comes from what each step is made of, so nobody writes it down

## Not taken

- Tasks that depend on each other by name, as in Make or Gradle

## Cost

- Compilers and generators of code run in a plan too, because the next steps depend on what they
  give
- A part of a pipeline cannot be chosen by name. A pipeline takes an argument for that, or is
  another file
