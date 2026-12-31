# Cidery

Build pipelines as [Emela](https://github.com/emela-lang/emela) programs.

A pipeline is a file: a program whose `main` is a chain of steps. A step is a function, and the steps
for a tool come from its press.

```emela
import Cidery.Emela.{emela_js, emela_project}
import Cidery.Core.Local.{Local}
import Cidery.Core.Report.{show_path}
import CideryJs.Bundler.{rolldown}

fn main() {
  with Local() { emela_project("app") |> emela_js |> rolldown |> show_path }
}
```

`emela run src/bundle.emel` runs it. `esbuild` in place of `rolldown` takes and gives the same.

Compilers of different languages work together. With
[cidery-mbt](https://github.com/Allianaab2m/cidery-mbt), this gives a program of Emela a function of
MoonBit, and makes one file of both:

```emela
with Local(), MoonBit {
  greet = moonbit_module("greet") |> moonbit_js
  emela_project("app") |> emela_js |> with_module("greet", greet) |> rolldown |> node([]) |> show
}
```

A step takes the type of artifact that the one before it gives: `emela_project` makes an `EmelaProject`,
`emela_js` a `JsModule`, and `cc` an `Executable`. So steps in the wrong order, such as
`emela_js |> exec`, are a type error. `emela_project` looks for a Pome.toml or an `.emel` file, and
refuses another path before a tool starts. `examples/pipelines`
has a file for each target, for another bundler and for tests.

## What Cidery promises

- `main` is the whole pipeline. A press gives steps to call: it cannot add one by itself, nor change
  another
- A plan and a run are the same program. There is no phase of configuration before the work
- It works in an ordinary directory, with the tools on your PATH. There is no store and no sandbox
- When Cidery does not know all that a step reads, the step runs. An old result is worse than a slow
  one. [What runs again](#what-runs-again) has the few cases where this does not hold

A step takes something that a step before it made, or makes something for the next one. Any tool that
does so can be a step, [with a press or without one](#a-tool-without-a-press). What does neither is not
for Cidery:

- Commands that make nothing and take nothing, lines for a shell, and tasks that depend on each other by
  name. The tasks of
  [mise](https://mise.jdx.dev) or [just](https://just.systems) do that, and can call `cidery`
- Getting tools and choosing their versions. See [Tools](#tools)
- Environment variables and `.env` files

## Presses

`Cidery.Core` has what every pipeline and every press needs, and knows no tool and no language. The
tools come from presses. These come with Cidery, as modules:

| Module | Steps | Needs on PATH |
|---|---|---|
| `Cidery.Emela` | `emela_project`, `emela_check`, `emela_format_check`, `emela_format`, `emela_js`, `emela_c`, `emela_wasm`, and `emela_js_tests`, `emela_c_tests`, `emela_wasm_tests` with `read_tests`, `show_tests`, `show_all_tests`, `require_passed` of `Cidery.Emela.TestReport` | `emela` |
| `Cidery.CCompile` | `cc`, for the C that `emela_c` or another compiler wrote | `cc` |
| `Cidery.Wasmtime` | `wasmtime` | `wasmtime` |

The others are Pomes of their own, in this repository or elsewhere, and go in the `Pome.toml` of your
pipelines next to Cidery:

| Pome | Module | Steps |
|---|---|---|
| [`presses/js`](presses/js) | `CideryJs.Bundler` | `rolldown`, `esbuild`, `bun_build`, `webpack` |
| | `CideryJs.Host` | `node`, `bun`, `deno` |
| | `CideryJs.Modules` | `js_file`, `with_module` |
| [`presses/protobuf`](presses/protobuf) | `CideryProtobuf` | `proto_module`, `buf_emela`, `buf` |
| [`presses/typescript`](presses/typescript) | `CideryTypescript` | `ts_project`, `ts_check`, `tsc`, `tsgo`, `swc`, `babel`, `sucrase`, `esbuild_transpile`, `bun_transpile`, `entry`, `generated`, `ts_module` |
| [`presses/vite`](presses/vite) | `CideryVite` | `vite_project`, `vite_build` |
| [`presses/cloudflare`](presses/cloudflare) | `CideryCloudflare` | `worker_build`, `site_build`, `deploy`, and `worker_preview`, `site_preview`, `deploy_preview` |
| [cidery-mbt](https://github.com/Allianaab2m/cidery-mbt) | `CideryMbt` | `moonbit_module`, `moonbit_js` |

A step runs its tool with the usual options. The one that ends with `_with` takes others, and you write
only what is not usual:

```emela
app |> rolldown
app |> rolldown_with(BundleOptions(minify: False, ..BUNDLE_OPTIONS))
emela_project_with("app", EmelaOptions(program: "/opt/emela/bin/emela", ..EMELA_OPTIONS)) |> emela_js
```

Steps that take and give the same types replace each other, as `rolldown` and `esbuild` do, and one
pipeline can use both. A function that leaves the choice to its caller takes the step as an argument:

```emela
fn release(bundle: fn(JsModule) -> JsModule fails StepFailed uses { Runner, Workspace }) {
  emela_project("app") |> emela_js |> bundle |> show_path
}
```

`Cidery.Emela` has no privilege: it uses `Cidery.Core` as a press in another Pome does.

How they fit together:

```
Your pipeline
┌──────────────────────────────────────────────────────────────────┐
│ with Local() {                                 how to run it     │
│   emela_project("app") |> emela_js |> rolldown chains the steps  │
│ }                                                                │
└────────────────────────────────┬─────────────────────────────────┘
                                 │ calls steps
                                 ▼
Presses, for each language or tool: functions from an artifact to the next
┌──────────────────────────────────────────────────────────────────┐
│  emela_js    EmelaProject ──▶ JsModule                           │
│  rolldown    JsModule     ──▶ JsModule                           │
│  emela_c     EmelaProject ──▶ CUnit                              │
│  cc          CUnit        ──▶ Executable                         │
└────────────────────────────────┬─────────────────────────────────┘
                                 │ asks to run a program
                                 ▼
Cidery.Core, which knows no language and no tool
┌──────────────────────────────────────────────────────────────────┐
│  Runner      skips a program, runs it, or shows it in a plan     │
│  Workspace   where the files are, and what is in them            │
│  Artifacts   the types of what goes from one step to the next    │
└──────────────┬───────────────────────────────┬───────────────────┘
               │ starts                        │ reads and writes
               ▼                               ▼
     programs on your PATH           .cidery/
     emela, rolldown, cc, buf        what the steps made, and of what (.key)
```

`Cidery.Core` has the steps that need no tool: `exec`, `install_as`, `write_to`, `show`, `show_path`.

## A tool without a press

`tool` of `Cidery.Core.CommandLine` makes a step out of a command line:

```emela
type Archive(file: File)

impl Archive: Artifact {
  fn file(artifact) { artifact.file }
}

fn tar(files: Sources) -> Archive fails StepFailed uses { Runner, Workspace } {
  args = [Text("-cf"), Out, input(files)]
  tool("tar", args, "app.tar", Unknown, |file| Archive(file:))
}

fn main() {
  with Local() { sources("app/src") |> tar |> show_path }
}
```

- `sources` starts with a file or a directory of the project
- `input` is the path of what a step before it made. The step depends on it because it is on the command
  line, so there is no list of inputs to keep in step with it
- `Out` is where the tool has to write. The place is in `.cidery`, and Cidery chooses it. Without `Out`
  the tool does not start, and a tool that makes no file there has failed
- `Joined([Text("--outfile="), Out])` is one word. No shell reads any of them
- `Unknown` says that the tool may read other files, so the step always runs, and so do the ones after
  it. `Only(reads: [])` says that it reads nothing besides its inputs, and `Only(reads:
  [Contents("tool.config")])` names what else, as in [What runs again](#what-runs-again). Then it runs
  only when one of them has changed. Nothing checks this, so say it only of a tool that you know
- The result has the type that you give it, so the steps after it are checked as those of a press are

It is for a tool that makes one file. `tar` above is a step as any other: in a Pome of its own, it is
[a press](#writing-a-press). See `examples/pipelines/src/archive.emel`.

## Start

Cidery is an experiment, and needs Emela 0.30 or later. In a project of Emela, with
[`cidery` installed](#install):

```sh
cidery init              # makes build/ with two pipelines
cidery                   # lists them
cidery native            # runs one
```

`cidery` is not needed to run a pipeline, only shorter. Without it, put the pipelines in a project next
to your program, such as `build/`:

```
my-app/
  Pome.toml
  src/main.emel
  build/
    Pome.toml
    src/bundle.emel
```

`build/Pome.toml` names Cidery and the presses that the pipelines use. `[external]` allows Cidery to
call the C and JS that it has of its own, such as to ask whether the output is a terminal:

```toml
[pome]
name = "example.com/my-app/build"
version = "0.1.0"
emela = "0.29.3"

[dependencies]
"github.com/emela-lang/cidery" = "v0.1.0"
"github.com/emela-lang/cidery/presses/js" = "v0.1.0"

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

`examples/pipelines` has more of them. With `rolldown` on your PATH, in a clone of this repository:

```sh
cd examples/pipelines
emela pome install
emela run src/bundle.emel
emela run src/test_native.emel
```

## Install

The command `cidery` is prebuilt for macOS (Apple Silicon) and Linux (x86_64). When it runs, it needs
`emela` and a C compiler (`cc`) on your PATH.

With [mise](https://mise.jdx.dev), which gets `emela` as well:

```sh
mise use -g github:emela-lang/emela github:emela-lang/cidery
```

Without `-g`, they go in the `mise.toml` of your project, so everyone there has the same versions.

Without mise, take the archive for your machine from the
[releases](https://github.com/emela-lang/cidery/releases), and put `cidery` in a directory on your PATH:

```sh
target=aarch64-apple-darwin    # or x86_64-unknown-linux-gnu
curl -fsSL "https://github.com/emela-lang/cidery/releases/download/v0.1.0/cidery-v0.1.0-$target.tar.gz" |
  tar -xz -C ~/.local/bin cidery
```

From the source, in a clone of this repository, with Node.js as well:

```sh
emela run build/src/cli.emel       # makes dist/cidery
cp dist/cidery ~/.local/bin/
```

## The command `cidery`

| | |
|---|---|
| `cidery` | Lists the pipelines: the files in `build/src` with a `main`, with the first line of their comment |
| `cidery <name> [arguments]` | Runs one. `cidery run <name>` is for a pipeline that is called `plan` or `init` |
| `cidery plan <name> [-v]` | Shows what it would do, and with `-v` the commands |
| `cidery init [path]` | Writes `build/`, and adds `.cidery/` to `.gitignore`. With the path of a clone of Cidery, or `CIDERY_HOME`, the pipelines use it in place of the release |

It builds an executable of a pipeline the first time, and again when a file that the compiler read for it
has changed, a header that its C files include, or `emela` or `cc` itself.
Otherwise the executable starts without the compiler.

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

Cidery looks at a tool before it takes an old result: at the contents of the file that starts, and at
its answer to `--version`. So another version makes the file again, however it was installed. The
shims of mise are the same file for every version, and `--version` tells them apart. Two builds of the
same version, as Nix may have, differ in the file.

## Plan

With the argument `plan`, a pipeline shows what it would do, as a tree of what is made out of what.
The file of the pipeline is the same:

```
$ cidery plan both
app
├─ = main.mjs        emela        unchanged, js
│  └─ ~ bundle.mjs   bun          changed: tool bun
└─ = main.c          emela        unchanged, native
   └─ + main         cc           new
```

`+` is a file to make, `~` one to make again, `=` one that stays, and `$` a program to run. `plan -v`
has the commands as well.

Only the compilers and the generators of code run in a plan, and they write to `.cidery`: the steps
after them depend on what they give. So a plan finds the errors of the program, and a C compiler or a
bundler that is not installed.
What a program would write is not known, and is empty in a plan.

## Output

Standard output has only the result of a pipeline, so `$(emela run src/bundle.emel)` is the path of
the bundle. What happens on the way goes to standard error, a line for each thing that is made:

```
✓ main.mjs          ← app           emela        js
= bundle.mjs        ← main.mjs      rolldown     unchanged
$ bundle.mjs                        node         0.1s
```

`✓` is made, `=` is still good, `$` is a program that has ended, and `✗` is what failed. Each line makes
sense by itself, so steps that run at the same time may write in any order.

On a terminal, the steps that run now are below these lines, with a spinner and the time so far. They
are drawn again in place, and go away when the step ends (Ctrl-C leaves the last ones):

```
✓ main.mjs          ← app           emela        js
⠹ bundle.mjs        ← main.mjs      rolldown     0.7s
⠹ main              ← main.c        cc           0.7s
```

A file, a pipe and a terminal with `TERM=dumb` get only the lines that stay.

Both outputs have colors on a terminal, and none in a file or a pipe. `NO_COLOR=1` turns them off, and
`FORCE_COLOR=1` on. `with Local(), Silent { ... }` takes the lines on standard error away.

Inside [`checks`](#checks-in-ci) the lines are of the checks, and not of the steps in them.

## Branches

What a step gives is a value, so a pipeline branches by using one twice:

```emela
app = emela_project("app")
app |> emela_js |> rolldown |> show_path
app |> emela_c |> cc |> show_path
```

Branches that do not need each other can run at the same time, with `Std.Task`:

```emela
(js, exe) = Task.both(|| app |> emela_js |> rolldown, || app |> emela_c |> cc)
```

## Checks in CI

A pipeline ends at the first step that fails. Inside `checks` of `Cidery.Core.Checks`, what is in a
`check` does not stop the others, and the exit code tells at the end whether all passed:

```emela
with Local() {
  checks(|| {
    app = emela_project("app")
    format = check("format", || emela_format_check(app))
    tests = check("tests", || {
      tests = emela_js_tests(app)
      tests.program |> node([]) |> read_tests(tests.plan) |> require_passed
    })
    program = check("program", || app |> emela_c |> cc)
    check("install", || {
      passed(format)
      passed(tests)
      passed(program) |> install_as("dist/app")
    })
  })
}
```

Each check that has ended has a line on standard error. On a terminal, the ones that run now are below.
Then standard output has what went wrong in full, and the checks that did not pass:

```
✓ format                  0.1s
✗ tests                   2.3s
✓ program                 1.2s
- install                 needs tests  0.0s

---- tests ----
...

FAILED   tests
skipped  install  needs tests

checks: FAILED. 2 passed; 1 failed; 1 skipped in 3.6s
```

`group` makes one line of several checks, such as those of a project. `build/src/ci.emel` has one for each
Pome:

```emela
group("presses/js", || {
  app = emela_project("presses/js")
  check("format", || emela_format_check(app))
  check("errors", || emela_check(app))
})
```

```
✓ presses/js              2 passed  0.3s
⠹ presses/vite            errors  0.1s
```

- A `check` counts by being called, so there is no list of them to forget one in. Without any, `checks`
  fails
- `passed` gives what another check gave, and the `check` around it is skipped there if that one did not
  pass. Nothing else opens a `Check`, so a step cannot take the result of a check that failed
- Start a check with its `passed`, because what is done before them stays done. Nothing tells you when you
  leave one out whose value is not used, such as `passed(tests)`
- A `check` passes if its work does not fail. A program that exits with another code than 0, and tests
  that did not pass, are values: end with `require_success` of `Cidery.Core.Report`, or with
  `require_passed`. `show` and `show_tests` give an exit code, which a `check` does not look at
- `proof` gives a `Proof` that a check has passed. A step of your own that takes one cannot be called without
  a check, as `deploy` of [`presses/cloudflare`](presses/cloudflare)
- With `Task.both`, checks run at the same time
- A plan runs only the compilers, so it prints the checks that fail already, and fails with them

## Errors and tests as values

The steps of `Cidery.Emela` take the answers of `emela compiler`, so what the compiler has to say is not
only a text:

- `emela_check` gives the warnings, and a program with errors fails with
  `CompileFailed(diagnostics:, rendered:)`. A `Diagnostic` has its code, message, location, labels and
  notes, and `rendered` is the text that `emela` shows for all of them
- `emela_js_tests`, `emela_c_tests` and `emela_wasm_tests` give a program that runs the tests, and the plan
  to read what it writes. Any step that runs such a program can run it:

  ```emela
  tests = emela_project("app") |> emela_c_tests
  tests.program |> cc |> exec([]) |> read_tests(tests.plan) |> show_tests
  ```

  `TestReport.results` has the outcome of each test, with the message and the place of an `assert` that
  failed
- `EmelaOptions(args: ["--filter=text"], ..EMELA_OPTIONS)` takes only the tests whose name has the text

## Generated code

Code that a tool writes is a pipeline of its own, which ends with `write_to` of `Cidery.Core.Generated`:

```emela
with Local() {
  proto_module("proto") |> buf_emela("Pb") |> emela_format |> write_to("app/src/pb")
}
```

Commit the code. The pipelines that build the app read it as any other, and need no generator.

```
proto
└─ ~ protoc-gen-emela   buf          changed: input proto
   └─ ✓ formatted       emela
      └─ ~ app/src/pb   write_to     1 new, 1 removed, 1 unchanged
              + task_v1.emel
              - todo_v1.emel
```

`write_to` takes away the files that it wrote before and that are not made any more. It writes nothing
if it would touch a file that it did not write, or one that was changed by hand since. It knows them
from `.key` in the directory, which belongs in the repository with the code.

See `examples/protobuf`, which has its tools in a `mise.toml`.

## What runs again

`cc`, `rolldown` and `buf` do not run when all of this is the same as the last time. A plan names
what is not:

| | |
|---|---|
| `input` | What the step before made |
| `command` | The command line |
| `tool` | The program: its file, and its `--version`. For `buf`, the plugin as well |
| `platform` | The operating system and the processor |
| `env` | The environment variables that the press names, such as `SDKROOT` and `NIX_LDFLAGS` for `cc` |
| `file`, `directory` | The files in `reads`, below |

The compiler of Emela tells which files and directories it has read. It does not run when all of them are
the same, and so are `emela`, the command line and the environment variables that it names. Otherwise it
runs, and the steps after it look at what it wrote; a change of the source that does not change the
output, such as a comment, stops there.

- When the compiler cannot tell all that its answer depends on, as when a Pome could not be fetched, it
  runs again the next time. So it does after a file was written while the compiler ran
- For C, `cc` is asked which files it reads (`cc -MM`), when the compiler of Emela does not know: a
  program with C files of its own (`@external`) is compiled again when one of them, or a header that they
  include, has changed
- A program of Emela with JS files of its own has no digest, because they may import any file. Its
  later steps always run
- So they do after a program that imports a package, until `with_module` provides it, and after a
  `js_file`
- A step whose `args` have `--config` or name a file always runs, because that file may read others. So
  does one of a tool that finds such a file by itself, as webpack does. With `reads`, which are all of
  these files, it runs when one of them has changed. `Variable("NAME")` in `reads` is an environment
  variable that such a file reads:

  ```emela
  rolldown_with(
    entry,
    BundleOptions(
      args: ["--config", "rolldown.config.mjs"],
      reads: [Contents("rolldown.config.mjs"), Variable("MODE")],
      ..BUNDLE_OPTIONS,
    ),
  )
  ```

  `Contents` and `Variable` are of `Cidery.Core.Options`, and so is `Directory("config")`, for all the
  files in a directory
- `protoc` looks at all the files in the directory of `proto_module`. With a `buf.yaml` in a directory
  above, which may name others, it always runs, until `BufOptions` has them in `reads`
- An environment variable that nobody names is not looked at, and neither is what a tool starts in
  turn, such as the `node` that runs a bundler
- The system headers and the libraries are not looked at, nor are the `tsconfig.json` and the
  `package.json` that a bundler finds by itself, or a change made by hand in `.cidery`. Delete
  `.cidery` after those

## Keeping `.cidery` in CI

`.cidery` can go to another machine, and what is in it is used there if the table above is the same.
Leave out `.cidery/local`: it has the digests of the tools of one machine, and the answers of the
compiler with absolute paths, and is made again.

```yaml
- uses: actions/cache@v4
  with:
    path: |
      .cidery/*
      !.cidery/local
    key: cidery-${{ runner.os }}-${{ runner.arch }}-${{ github.sha }}
    restore-keys: cidery-${{ runner.os }}-${{ runner.arch }}-
```

A program with C files of its own is compiled again when the project is in another directory, because
the command line has their absolute paths. Take a `.cidery` only from where you would take an
executable: nothing checks that its files are what the tools made.

## Writing a press

A press is a Pome, in any repository. It depends on Cidery and imports only `Cidery.Core`, unless it
is for another press. By convention its name is `cidery-<tool>`, which makes the
import `Cidery<Tool>`. [cidery-mbt](https://github.com/Allianaab2m/cidery-mbt) adds a language in one
file.

A press is functions: a step `<tool>` with the usual options, and `<tool>_with` for a type of options and
a const with the usual ones. For a tool that makes one file, call `make_file` of
`Cidery.Core.CommandLine`, with the arguments that [`tool`](#a-tool-without-a-press) takes. See
`presses/js/src/bundler.emel`. A press needs no effect and no handler of its own: how to run a program
belongs to `Runner`, and which one to run is the step.

For anything else, a step does not start the tool itself. It asks `Runner`, which plans, caches, shows the
step and turns a failure into `StepFailed`:

| `Runner` | For |
|---|---|
| `make(step, request, inputs, options, out)` | A tool that makes the file `out`. It does not run when nothing has changed, nor in a plan. `inputs` are all the files that it reads. `options` (`Cidery.Core.Options`) has the options of the pipeline and the environment variables that change what the tool makes, or is `NO_OPTIONS`. Its `starts` are the programs that the tool starts in turn, such as a plugin |
| `make_directory(step, request, inputs, options, out)` | A tool that makes the files in the directory `out`, such as a generator of code. As `make`, but it runs in a plan when something has changed, because the next steps need the files. `out` is empty when the tool starts. It fails if `out` has files that no step made |
| `build(step, request, from)`, `ask(step, request, from)` | A compiler, which finds out by itself what has changed. It runs in a plan as well. `ask` gives what it answered, and shows that it runs if `from` is the file it is about |
| `answer(step, request, from, options, known)` | `ask` for a compiler that tells what it has read. It does not run when nothing of that has changed. `known` takes it out of the answer, as `Inputs` of `Cidery.Core.Inputs`, with the files that the compiler made |
| `write(step, from, what, about, details, work)` | A change of files of the project. A plan shows `details` and does not do the work |
| `compiled(step, from, file, about)` | Shows what the compiler made |
| `run(step, request, program, what)` | A program that runs for its output |

`Workspace` opens a `File` (`locate`) and gives a directory for the output (`output`). What goes from
one step to the next is a type with a `File` in it, such as `JsModule(file:, needs:)`, `Executable` or
`WasmComponent` of `Cidery.Core.Artifacts`. A compiler returns one with `ws.made(path, id)`, where `id` tells
what is in the output, or `text_file(step, path)` and `directory(step, path)`, which make it from the
contents. The steps after it are cached by `id`. `needs` are the packages that a JS module imports.

For an artifact of its own, such as a project of its language, a press has an `opaque` type with an `impl`
of `Artifact`, and a step that looks at the path and makes one. Nobody else can.

`Cidery.Core.Testing` has `observe`, which runs a pipeline without starting a program and gives the command
lines. See `test/cc_test.emel`.

`File` is opaque, and only `Workspace` opens it.

## Working on Cidery

Cidery builds and tests itself. `build/` has its pipelines:

```sh
cidery cli      # makes dist/cidery
cidery ci       # errors, formatting and tests of every Pome here, on JS and native
cidery plan ci  # the same without running the tests
```

Without a `cidery` yet, `emela run build/src/ci.emel` does the same.

[`docs/decisions`](docs/decisions) has why Cidery is as it is. Look there before a change of how it works.

## Known limits

- The directory of a step's output is named after the command, not after the contents of its input.
  Building again overwrites it, and two builds of the same thing at the same time write to the same
  files.
- `show` prints when the program has ended. The program has no standard input, and an HTTP service,
  which does not end, shows nothing.

## License

MIT
