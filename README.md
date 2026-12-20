# Cidery

Build pipelines as [Emela](https://github.com/emela-lang/emela) programs.

A pipeline is a file: a program whose `main` is a chain of steps.

```emela
import Cidery.Compiler.{emela_js}
import Cidery.JsBundle.{bundle}
import Cidery.Report.{show_path}
import Cidery.Source.{source}
import Cidery.Tools.{Tools}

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

## Start

Cidery is an experiment, and no release of Emela can build it yet. It needs an `emela` from the
branch `experimental/compiler-api` of the repository of Emela, as `emela` on your PATH:

```sh
cargo build --release -p emela-cli    # makes target/release/emela
```

To see it work, with `rolldown` on your PATH as well:

```sh
cd examples/pipelines
emela pome install
emela run src/bundle.emel
emela run src/test_native.emel
```

To build a program of your own, put the pipelines in a project next to it, such as `build/`:

```
my-app/
  Pome.toml
  src/main.emel
  build/
    Pome.toml
    src/bundle.emel
```

`build/Pome.toml` points to clones of this repository and of
[Blush](https://github.com/emela-lang/blush), which styles the output, as paths from `build/`.
`[external]` allows Cidery to ask whether the output is a terminal:

```toml
[pome]
name = "example.com/my-app/build"
version = "0.1.0"
emela = "0.29.2"

[dependencies]
"github.com/emela-lang/cidery" = "v0.1.0"

[replace]
"github.com/emela-lang/cidery" = { path = "../../cidery" }
"github.com/emela-lang/blush" = { path = "../../blush" }

[external]
allow = ["github.com/emela-lang/cidery"]
```

`build/src/bundle.emel` is the file at the top of this page, with `source(".")`. Paths are relative
to the directory you are in, so run it from `my-app`:

```sh
(cd build && emela pome install)
emela run build/src/bundle.emel            # prints the path of the bundle
emela run build/src/bundle.emel -- plan    # shows what it would do
```

The output goes to `.cidery`, which belongs in `.gitignore`. Pipelines run on JS and native. The
tools are the ones on your PATH: Cidery does not fetch them.

## Plan

With the argument `plan`, a pipeline shows what it would do. The file of the pipeline is the same:

```
$ emela run src/run_native.emel -- plan
   app
|> emela       = main.c          unchanged, native, from 1 file
|> cc          ~ main            changed
                 ./.cidery/emela-295650539-498227513/main
                 cc -std=c11 -O2 ... -o main main.c emela_runtime.c ... -lm
|> run         $ main
                 ./.cidery/emela-295650539-498227513/main
|> show          prints what the program wrote, and ends with its exit code
```

`+` is a file to make, `~` one to make again, `=` one that stays, and `$` a program to run.

Only the Emela compiler runs in a plan, and it writes to `.cidery`: the steps after it depend on
what it gives. So a plan finds the errors of the program, and a C compiler or a bundler that is not
installed. What a program would write is not known, and is empty in a plan.

## Output

Standard output has only the result of a pipeline, so `$(emela run src/bundle.emel)` is the path of
the bundle. What happens on the way goes to standard error:

```
   app
|> emela       ✓ main.mjs        js, from 1 file
|> rolldown    = bundle.mjs      unchanged
```

A step has the form that it has in the code: `✓` has made its file, `=` had nothing to do, `$` starts
a program, and `✗` has failed.

Both outputs have colors on a terminal, and none in a file or a pipe. `NO_COLOR=1` turns them off, and
`FORCE_COLOR=1` on. `with Tools, Silent { ... }` takes the lines on standard error away.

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
| `Source` | `source` | | |
| `Workspace` | | `Workspace`, which opens artifacts | `LocalWorkspace` |
| `Compiler` | `emela_check`, `emela_js`, `emela_c`, `emela_wasm`, and `emela_js_tests`, `emela_c_tests`, `emela_wasm_tests` | `Compiler` | `EmelaCompiler` |
| `CCompile` | `cc` | `CCompile` | `Cc` |
| `JsBundle` | `bundle` | `JsBundle` | `Rolldown`, `Esbuild` |
| `Launch` | `node`, `exec`, `wasmtime` | `Launch` | `Hosts` |
| `Report` | `show`, `show_path` | | |
| `TestReport` | `read_tests`, `show_tests` | | |
| `Progress` | | `Progress`, for the warnings and what happens on the way | `ProgressToStderr`, `Silent` |
| `Terminal` | | `Terminal`, whether people see the output | `SystemTerminal`, `StdoutInk` |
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
