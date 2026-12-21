# Cidery

Build pipelines as [Emela](https://github.com/emela-lang/emela) programs.

A pipeline is a file: a program whose `main` is a chain of steps. The steps come from plugins, and
the `with` names the ones to use.

```emela
import Cidery.Emela.{Emela, emela_js, emela_project}
import Cidery.Core.Local.{Local}
import Cidery.Core.Report.{show_path}
import CideryJs.Bundler.{Rolldown, bundle}

fn main() {
  with Local, Emela, Rolldown { emela_project("app") |> emela_js |> bundle |> show_path }
}
```

`emela run src/bundle.emel` runs it. With `Esbuild` in place of `Rolldown`, the chain stays the same.

Compilers of different languages work together. With
[cidery-mbt](https://github.com/Allianaab2m/cidery-mbt), this gives a program of Emela a function of
MoonBit, and makes one file of both:

```emela
with Local, Emela, MoonBit, Rolldown, Node {
  greet = moonbit_module("greet") |> moonbit_js
  emela_project("app") |> emela_js |> with_module("greet", greet) |> bundle |> run_js([]) |> show
}
```

A step takes the kind of thing that the one before it gives: `emela_project` makes an `EmelaProject`,
`emela_js` a `JsModule`, and `cc` an `Executable`. So steps in the wrong order, such as
`emela_js |> exec`, are a type error. `emela_project` looks for a Pome.toml or an `.emel` file, and
refuses another path before a tool starts. `examples/pipelines`
has a file for each target, for another bundler and for tests.

## What Cidery promises

- `main` is the whole pipeline. A plugin gives steps to call: it cannot add one by itself, nor change
  another
- A plan and a run are the same program. There is no phase of configuration before the work
- It works in an ordinary directory, with the tools on your PATH. There is no store and no sandbox
- When Cidery does not know all that a step reads, the step runs. An old result is worse than a slow
  one. [What runs again](#what-runs-again) has the few cases where this does not hold

A step takes something that a step before it made, or makes something for the next one. What does
neither is not for Cidery:

- Steps of any shell command, and tasks that depend on each other by name. The tasks of
  [mise](https://mise.jdx.dev) or [just](https://just.systems) do that, and can call `cidery`
- Getting tools and choosing their versions. See [Tools](#tools)
- Environment variables and `.env` files

## Plugins

`Cidery.Core` has what every pipeline and every plugin needs, and knows no tool and no language. The
tools are plugins. These come with Cidery, as modules:

| Module | `with` | Steps | Needs on PATH |
|---|---|---|---|
| `Cidery.Emela` | `Emela` | `emela_project`, `emela_check`, `emela_format_check`, `emela_format`, `emela_js`, `emela_c`, `emela_wasm`, and `emela_js_tests`, `emela_c_tests`, `emela_wasm_tests` with `read_tests`, `show_tests`, `show_all_tests` of `Cidery.Emela.TestReport` | `emela` |
| `Cidery.CCompile` | `Cc` | `cc` | `cc` |
| `Cidery.WasmHost` | `Wasmtime` | `run_wasm` | `wasmtime` |

The others are Pomes of their own, in this repository or elsewhere, and go in the `Pome.toml` of your
pipelines next to Cidery:

| Pome | Module | `with` | Steps |
|---|---|---|---|
| [`plugins/js`](plugins/js) | `CideryJs.Bundler` | `Rolldown`, `Esbuild`, `BunBuild`, `Webpack` | `bundle` |
| | `CideryJs.Host` | `Node`, `Bun`, `Deno` | `run_js` |
| | `CideryJs.Modules` | | `js_file`, `with_module` |
| [`plugins/protobuf`](plugins/protobuf) | `CideryProtobuf` | `Buf` | `proto_module`, `protoc_emela`, `protoc` |
| [cidery-mbt](https://github.com/Allianaab2m/cidery-mbt) | `CideryMbt` | `MoonBit` | `moonbit_module`, `moonbit_js` |

Each has a handler for other options, such as `RolldownCli(program:, minify:, args:, reads:)` in place of
`Rolldown`. `Emela` has no privilege: it uses `Cidery.Core` as a plugin in another Pome does.

There are two kinds:

- A plugin that fills a **role** brings a handler. The role is an effect with its step, such as
  `Bundler` (`bundle`) and `JsHost` (`run_js`) of CideryJs, and `CCompile` (`cc`) and `WasmHost`
  (`run_wasm`) of Cidery. Plugins for the same role replace each other, and a pipeline uses one
- A plugin that adds a **language** brings its own effect and steps, named after it. Several work in
  the same pipeline

`Cidery.Core` has the steps that need no tool: `exec`, `install_as`, `write_to`, `show`, `show_path`.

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

Until there is a release, `[replace]` in `build/Pome.toml` points to clones of this repository and of [Blush](https://github.com/emela-lang/blush), which styles
the output. `[external]` allows Cidery to ask whether the output is a terminal:

```toml
[pome]
name = "example.com/my-app/build"
version = "0.1.0"
emela = "0.29.2"

[dependencies]
"github.com/emela-lang/cidery" = "v0.1.0"
"github.com/emela-lang/cidery/plugins/js" = "v0.1.0"

[replace]
"github.com/emela-lang/blush" = { path = "../../blush" }
"github.com/emela-lang/cidery" = { path = "../../cidery" }
"github.com/emela-lang/cidery/plugins/js" = { path = "../../cidery/plugins/js" }

[external]
allow = ["github.com/emela-lang/cidery"]
```

`build/src/bundle.emel` is the file at the top of this page, with `emela_project(".")`. Paths are relative
to the directory you are in, so run it from `my-app`:

```sh
(cd build && emela pome install)
emela run build/src/bundle.emel            # prints the path of the bundle
emela run build/src/bundle.emel -- plan    # shows what it would do
```

The output goes to `.cidery`, which belongs in `.gitignore`. Pipelines run on JS and native.

## The command `cidery`

`cli/` is a command that saves typing. It needs `emela` and `cc` on your PATH:

```sh
(cd build && emela pome install)
emela run build/src/cli.emel       # makes dist/cidery
cp dist/cidery ~/.local/bin/       # or another directory on your PATH
```

In a project of Emela, with a clone of Cidery next to it:

```sh
cidery init ../cidery    # makes build/ with two pipelines
cidery                   # lists them
cidery plan native
cidery native
```

| | |
|---|---|
| `cidery` | Lists the pipelines: the files in `build/src` with a `main`, with the first line of their comment |
| `cidery <name> [arguments]` | Runs one. `cidery run <name>` is for a pipeline that is called `plan` or `init` |
| `cidery plan <name> [-v]` | Shows what it would do, and with `-v` the commands |
| `cidery init [path]` | Writes `build/`, and adds `.cidery/` to `.gitignore`. The path is the one of a clone of Cidery, or `CIDERY_HOME` |

It builds an executable of a pipeline the first time, and again when a source of the pipeline, of
Cidery or of a plugin, its `Pome.toml` or its `Pome.lock` has changed, or a header that its C files
include, or the version of `emela` or `cc`. Otherwise the executable starts without the compiler. An
`emela` that was built from changed sources without a commit may have the same version: delete
`.cidery` after that.

## Tools

Cidery runs the tools that are on your PATH, and does not get them. To have the same versions on every
machine, use a tool for that, such as [mise](https://mise.jdx.dev), with a `mise.toml` in your project:

```toml
[tools]
node = "24.11.1"
"npm:rolldown" = "1.5.1"
wasmtime = "51.0.2"
```

```sh
mise install
mise exec -- cidery bundle    # or `cidery bundle`, in a shell with `mise activate`
```

Cidery asks a tool for its version before it takes an old result, so another version makes the file
again, however it was installed.

## Plan

With the argument `plan`, a pipeline shows what it would do, as a tree of what is made out of what.
The file of the pipeline is the same:

```
$ cidery plan both
app
├─ = main.mjs        emela        unchanged, js, from 1 file
│  └─ ~ bundle.mjs   bun          changed
└─ = main.c          emela        unchanged, native, from 1 file
   └─ + main         cc           new
```

`+` is a file to make, `~` one to make again, `=` one that stays, and `$` a program to run. `plan -v`
has the commands as well.

Only the compilers run in a plan, and they write to `.cidery`: the steps after it depend on what it
gives. So a plan finds the errors of the program, and a C compiler or a bundler that is not installed.
What a program would write is not known, and is empty in a plan.

## Output

Standard output has only the result of a pipeline, so `$(emela run src/bundle.emel)` is the path of
the bundle. What happens on the way goes to standard error, a line for each thing that is made:

```
✓ main.mjs          ← app           emela        js, from 1 file
= bundle.mjs        ← main.mjs      rolldown     unchanged
$ bundle.mjs                        node
```

`✓` is made, `=` is still good, `$` is a program that starts, and `✗` is what failed. Each line makes
sense by itself, so steps that run at the same time may write in any order.

On a terminal, the steps that run now are below these lines, with a spinner and the time so far. They
are drawn again in place, and go away when the step ends (Ctrl-C leaves the last ones):

```
✓ main.mjs          ← app           emela        js, from 1 file
⠹ bundle.mjs        ← main.mjs      rolldown     0.7s
⠹ main              ← main.c        cc           0.7s
```

A file, a pipe and a terminal with `TERM=dumb` get only the lines that stay.

Both outputs have colors on a terminal, and none in a file or a pipe. `NO_COLOR=1` turns them off, and
`FORCE_COLOR=1` on. `with Local, Silent { ... }` takes the lines on standard error away.

## Branches

What a step gives is a value, so a pipeline branches by using one twice:

```emela
app = emela_project("app")
_ = app |> emela_js |> bundle |> show_path
app |> emela_c |> cc |> show_path
```

Branches that do not need each other can run at the same time, with `Std.Task`:

```emela
(js, exe) = Task.both(|| app |> emela_js |> bundle, || app |> emela_c |> cc)
```

## Generated code

Code that a tool writes is a pipeline of its own, which ends with `write_to` of `Cidery.Core.Generated`:

```emela
with Local, Emela, Buf {
  proto_module("proto") |> protoc_emela("Pb") |> emela_format |> write_to("app/src/pb")
}
```

Commit the code. The pipelines that build the app read it as any other, and need no generator.

```
proto
└─ ✓ 2 files          buf          protoc-gen-emela
   └─ ~ app/src/pb    write_to     1 new, 1 removed, 1 unchanged
           + task_v1.emel
           - todo_v1.emel
```

`write_to` takes away the files that it wrote before and that are not made any more. It writes nothing
if it would touch a file that it did not write, or one that was changed by hand since. It knows them
from `.key` in the directory, which belongs in the repository with the code.

See `examples/protobuf`, which has its tools in a `mise.toml`.

## What runs again

`cc` and `bundle` do not run when their input, their command line and the version of the tool
(`--version`) are the same as the last time. The compiler always runs, and gives a digest of what it
wrote; a change of the source that does not change the output, such as a comment, stops there.

- For C, `cc` is asked which files it reads (`cc -MM`), when the compiler does not tell: a program of
  Emela with C files of its own (`@external`) is compiled again when one of them, or a header that they
  include, has changed
- A program of Emela with JS files of its own has no digest, because they may import any file. Its
  later steps always run
- So they do after a program that imports a package, until `with_module` provides it, and after a
  `js_file`
- A step whose `args` have `--config` or name a file always runs, because that file may read others. So
  does one of a tool that finds such a file by itself, as webpack does. With `reads`, which are all of
  these files, it runs when one of them has changed:

  ```emela
  RolldownCli(
    program: "rolldown",
    minify: True,
    args: ["--config", "rolldown.config.mjs"],
    reads: ["rolldown.config.mjs"],
  )
  ```
- The system headers and the libraries are not looked at, nor are the `tsconfig.json` and the
  `package.json` that a bundler finds by itself, or a change made by hand in `.cidery`. Delete
  `.cidery` after those

## Writing a plugin

A plugin is a Pome, in any repository. It depends on Cidery and imports only `Cidery.Core`, unless it
is for another plugin. By convention its name is `cidery-<tool>`, which makes the
import `Cidery<Tool>`. [cidery-mbt](https://github.com/Allianaab2m/cidery-mbt) adds a language in one
file, and `plugins/js/src/host.emel` has a role and the handlers that fill it. It has an effect for what it does (for a role, the one of Cidery), a
handler that runs the tool, and a layer with the usual options.

The handler does not start the tool itself. It asks `Runner`, which plans, caches, shows the step and
turns a failure into `StepFailed`:

| `Runner` | For |
|---|---|
| `make(step, request, inputs, out)` | A tool that makes the file `out`. It does not run when nothing has changed, nor in a plan. `inputs` are all the files that it reads. For options of the pipeline, pass one through `with_options` of `Cidery.Core.Options` |
| `build(step, request, from)`, `ask(step, request, from)` | A compiler, which finds out by itself what has changed. It runs in a plan as well. `ask` gives what it answered, and shows that it runs if `from` is the file it is about |
| `write(step, from, what, about, details, work)` | A change of files of the project. A plan shows `details` and does not do the work |
| `compiled(step, from, file, about)` | Shows what the compiler made |
| `run(step, request, program, what)` | A program that runs for its output |

`Workspace` opens a `File` (`locate`) and gives a directory for the output (`output`). What goes from
one step to the next is a type with a `File` in it, such as `JsModule(file:, needs:)`, `Executable` or
`WasmComponent` of `Cidery.Core.Kinds`. A compiler returns one with `ws.made(path, id)`, where `id` tells
what is in the output, or `text_file(step, path)`, which makes it from the contents. The steps after
it are cached by `id`. `needs` are the packages that a JS module imports.

For a kind of its own, such as a project of its language, a plugin has an `opaque` type with an `impl`
of `Artifact`, and a step that looks at the path and makes one. Nobody else can.

`Cidery.Core.Testing` has `observe`, which runs a pipeline without starting a program and gives the command
lines. See `test/cc_test.emel`.

`File` is opaque, and only `Workspace` opens it. A fn without `Workspace` in its `uses` cannot look at
what a step made.

## Working on Cidery

Cidery builds and tests itself. `build/` has its pipelines:

```sh
cidery cli      # makes dist/cidery
cidery test     # the tests of Cidery, its plugins and its command, on JS and native
cidery check    # errors and formatting in every Pome here
```

Without a `cidery` yet, `emela run build/src/test.emel` does the same.

## Known limits

- The directory of a step's output is named after the command, not after the contents of its input.
  Building again overwrites it, and two builds of the same thing at the same time write to the same
  files.
- `show` prints when the program has ended. The program has no standard input, and an HTTP service,
  which does not end, shows nothing.
