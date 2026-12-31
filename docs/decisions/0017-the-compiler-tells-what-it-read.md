# 0017. The compiler tells what it has read, and starts no other program

Accepted · 2026-12-26. Replaces [0016](0016-commands-that-emela-has.md)

## Decision

`Cidery.Emela` runs `emela compiler check` and `emit`, and reads their JSON. The C compiler and what runs
the tests are steps of their own: `emela_c |> cc`, and `emela_c_tests` with `exec` and `read_tests`. A
compiler that tells what it has read is asked with `answer` of `Runner`, which does not start it when
nothing of that has changed. Cidery needs Emela 0.30.

`emela fmt` stays as it is, and so does `Cidery.Core.Command`, since Emela 0.30 has no `Std.Command` either.

## Why

- `emela compiler` is now in the specification of Emela
  ([the proposal](https://github.com/emela-lang/spec/blob/main/proposals/compiler-command.md)), so it no
  longer takes an `emela` built from a branch of its own. That was the reason for 0016
- With `inputs`, Cidery does not guess what the compiler reads. It took all of `src`, and read `[replace]`
  and the `#include`s by itself
- A change that gives the same C, such as a comment, does not run the C compiler, which takes most of the
  time
- Errors and the results of tests are values

## Not taken

- `emela_native` and `emela_test` next to the new steps. There would be two ways to do the same, and they
  hide the C compiler and the host in a step for `emela`. `EMELA_CC` and `EMELA_CC_ARGS` went with them: the C
  compiler is an option of `cc_with`
- `CompileFailed` as it was, with the diagnostics from another step. The errors that only `emit` finds
  would stay a text. Consistent types were worth more than the programs that use 0.1.0
- Keeping the files that `cc -MM` names, to ask it less often. A new header may come before the old one
- Trusting an answer when a file was written while the compiler ran. It is not kept then, as nothing tells
  which contents the compiler saw

## Cost

- Emela 0.29 cannot run the pipelines. The step says so
- Another `api` than 1 stops the step, until Cidery knows it
- An answer has absolute paths. It is kept in `.cidery/local`, so the compiler runs again on another machine
- `cc -MM` runs each time for a program with C files of its own
