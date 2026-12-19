# Cidery

Build pipelines as [Emela](https://github.com/emela-lang/emela) programs.

A pipeline is a file: a program whose `main` is a chain of steps.

```emela
import Cidery.Compiler.{emela_js}
import Cidery.JsBundle.{bundle}
import Cidery.Report.{show_path}
import Cidery.Tools.{Tools}
import Cidery.Workspace.{source}

fn main() {
  with Tools { source("app") |> emela_js |> bundle |> show_path }
}
```

`emela run src/bundle.emel` runs it. Other chains, each a file in `examples/pipelines`:

```emela
source("app") |> emela_check
source("app") |> emela_js |> bundle |> node([]) |> show
source("app") |> emela_c |> cc |> exec([]) |> show
source("app") |> emela_wasm |> wasmtime([]) |> show
```

The program that runs tests comes with the plan of the tests, which the last steps need:

```emela
tests = source("app") |> emela_c_tests
tests.program |> cc |> exec([]) |> read_tests(tests.plan) |> show_tests
```

`emela_c` gives the command line of a C compiler, and `cc` takes one, so `emela_js |> cc` is a type
error.

## Plan

With the argument `plan`, a pipeline shows what it would do. The file of the pipeline is the same:

```
$ emela run src/run_native.emel -- plan
emela     = ./.cidery/emela-295650539-498227513/main.c  (unchanged)
            native, from 1 file
cc        + ./.cidery/emela-295650539-498227513/main  (new)
            cc -std=c11 -O2 ... -o main main.c emela_runtime.c ... -lm
run       $ ./.cidery/emela-295650539-498227513/main
            prints what the program wrote, and ends with its exit code
```

`+` is a file to make, `~` one to make again, `=` one that stays, and `$` a program to run.

Only the Emela compiler runs in a plan, and it writes to `.cidery`: the steps after it depend on
what it gives. So a plan finds the errors of the program, and a C compiler or a bundler that is not
installed. What a program would write is not known, and is empty in a plan.

## What runs again

`cc` and `bundle` do not run when their input, their command line and the version of the tool
(`--version`) are the same as the last time. The compiler always runs, and gives a digest of what it
wrote; a change of the source that does not change the output, such as a comment, stops there.

- A program with host files of its own (`@external` with a file or a package) has no digest, because
  they may read any file. Its later steps always run
- So do the steps after a `source` that is not compiled by `emela`
- The files that the arguments of a handler name (`--config`), the system headers and the libraries
  are not looked at, and neither is a change made by hand in `.cidery`. Delete `.cidery` to make
  everything again

## Steps

| Module | Steps | Effect | Handlers |
|---|---|---|---|
| `Workspace` | `source` | `Workspace` | `LocalWorkspace` |
| `Compiler` | `emela_check`, `emela_js`, `emela_c`, `emela_wasm`, and `emela_js_tests`, `emela_c_tests`, `emela_wasm_tests` | `Compiler` | `EmelaCompiler` |
| `CCompile` | `cc` | `CCompile` | `Cc` |
| `JsBundle` | `bundle` | `JsBundle` | `Rolldown`, `Esbuild` |
| `Launch` | `node`, `exec`, `wasmtime` | `Launch` | `Hosts` |
| `Report` | `show`, `show_path` | `Report`, for the warnings | `ReportToStderr`, `Silent` |
| `TestReport` | `read_tests`, `show_tests` | | |
| `Runner` | | `Runner`, which starts the programs of the other steps | `RunOrPlan` |

A step is a fn over an effect, and a tool is a handler of the effect. `Tools` is a layer with a
handler for each. To use another tool, write its handler after the layer; the chain does not change:

```emela
with Tools, Esbuild(program: "esbuild", minify: True, args: []) {
  source("app") |> emela_js |> bundle |> show_path
}
```

A pipeline that fails ends with exit code 1 and says why. `show` and `show_tests` give the exit code
of the program and of the tests.

## Status

An experiment, which no release of Emela can build yet. It runs on JS and native, and needs an
`emela` built from one of these branches:

- `experimental/std-command` has `Std.Command`, which is enough for `EmelaCompile` (compiles to JS
  with `emela build`) and `JsBundle`
- `experimental/compiler-api` has `emela compiler` as well, which `EmelaCompiler` starts

Not there yet: fetching the tools.
`emela`, `rolldown` and `esbuild` are the ones on your PATH.

## Try it

`emela` (from `experimental/compiler-api`) and `rolldown` have to be on your PATH.

```sh
cd examples/pipelines
emela pome install
emela run src/bundle.emel
emela run src/test_native.emel
```

`examples/web` chooses the bundler with an argument, and works with `experimental/std-command`.

## Adding a tool

Write a handler of the effect of the step. `Workspace` opens artifacts and gives a directory for
the output, and `Runner.make` starts a program, or plans it, and turns its failure into
`StepFailed`. Give it every artifact that the program reads. See `src/js_bundle.emel`.

`Artifact` is opaque, and only `Workspace` opens it. A fn without `Workspace` in its `uses`
cannot look at what a step made.

## Known limits

- The directory of a step's output is named after the command, not after the contents of its input.
  Building again overwrites it, and two builds of the same thing at the same time write to the same
  files.
- When a signal ends the build (Ctrl-C), a tool that is running is left running.
- `show` prints when the program has ended. The program has no standard input, and an HTTP service,
  which does not end, shows nothing.
