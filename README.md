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

Not there yet: a cache, showing the plan of a pipeline without running it, and fetching the tools.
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
the output, and `Tool.run` starts a program and turns its failure into `StepFailed`. See
`src/js_bundle.emel`.

`Artifact` is opaque, and only `Workspace` opens it. A fn without `Workspace` in its `uses`
cannot look at what a step made.

## Known limits

- The directory of a step's output is named after the command, not after the contents of its input.
  Building again overwrites it, and two builds of the same thing at the same time write to the same
  files.
- When a signal ends the build (Ctrl-C), a tool that is running is left running.
- `show` prints when the program has ended. The program has no standard input, and an HTTP service,
  which does not end, shows nothing.
