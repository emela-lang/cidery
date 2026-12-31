# 0016. Cidery uses only what a release of Emela has

Superseded by [0017](0017-the-compiler-tells-what-it-read.md) · 2026-12-21

## Decision

`Cidery.Emela` runs `emela check`, `build`, `test` and `fmt`, and reads their exit codes and the names of
the files that they write. Programs start with `Cidery.Core.Command`, a copy of the prototype of
`Std.Command`.

## Why

- Cidery can have a release before Emela has `Std.Command`
  ([spec#39](https://github.com/emela-lang/spec/pull/39)) and a command for build tools. Before this, it
  needed an `emela` built from a branch
- `emela compiler`, which that branch has, changes what a user of `emela` can see. That takes a proposal,
  also if the command is not documented

## Not taken

- `emela_c |> cc` with `EMELA_CC=true`, which writes the C and compiles nothing. The files next to the
  executable are up to the implementation
- The names `emela_c`, `emela_js_tests`, `emela_c_tests` and `emela_wasm_tests` for the steps of now.
  They are free for steps that stop before the C compiler and before the tests run

## Cost

- No step between the compiler and the C compiler, nor between the tests and what runs them. Errors
  are a text
- `emela` does not tell which files it read, so Cidery takes all of `src`
- `Request` and `Output` of `Cidery.Core.Command` are in the types of `Runner`. To go to `Std.Command` later
  breaks every press
