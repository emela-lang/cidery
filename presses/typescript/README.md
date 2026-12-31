# CideryTypescript

TypeScript in pipelines of [Cidery](../..), with the compiler that you like.

```emela
import Cidery.Core.Local.{Local}
import Cidery.Core.Report.{show_path}
import CideryJs.Bundler.{rolldown}
import CideryTypescript.{entry, ts_project, tsc}

fn main() {
  with Local() { ts_project("app") |> tsc |> entry("main.js") |> rolldown |> show_path }
}
```

- `ts_project` takes the directory of the project, which is the working directory or below it, with its
  sources in `src`. `ts_project_with` takes another directory for them, and another tsconfig
- A compiler gives `JsFiles`, with a file for each source
- `entry` takes one module out of them, for a bundler or a JS host of [`presses/js`](../js)
- `generated` takes all of them, for `write_to("app/dist")` of `Cidery.Core.Generated`

## Compilers

All of them take a `TsProject` and give `JsFiles` with the same layout, so one replaces another.

| Step | Needs | Looks at the types | `./a.ts` in an import becomes `./a.js` |
|---|---|---|---|
| `tsc` | typescript | yes | with `rewriteRelativeImportExtensions` in the tsconfig |
| `tsgo` | @typescript/native-preview | yes | the same |
| `swc` | @swc/cli, @swc/core | no | yes, without a `.swcrc` |
| `babel` | @babel/cli, @babel/core, @babel/preset-typescript | no | with `rewriteImportExtensions` of the preset |
| `sucrase` | sucrase | no | no |
| `esbuild_transpile` | esbuild | no | no |
| `bun_transpile` | bun | no | no |

- Where it says no, write `./a.js` in the sources. The compiler does not complain about `./a.ts`, but the
  JS that it makes looks for a file that is not there
- `ts_check` looks at the types with `tsc` and makes nothing, for a pipeline with a compiler that does not
- `babel`, `sucrase`, `esbuild_transpile` and `bun_transpile` refuse a project with a `.mts` or a `.cts`,
  because they make no `.mjs` or `.cjs` of it
- A compiler starts in the directory of the project, and finds its configuration as usual. A path that it
  writes in an error is relative to that
- The one in the `node_modules` of the project comes before the one on your PATH
- `tsc -b` with project references is not there

For another compiler, write a step with `compiled_by`:

```emela
fn my_compiler(project: TsProject) -> JsFiles
  fails StepFailed
  uses { FileSystem, Runner, Workspace } {
  compiled_by(project, "my-compiler", TS_OPTIONS, FromSource, |place| {
    [place.source, "--out", place.out]
  })
}
```

## Without a compiler

`rolldown`, `esbuild`, `bun_build`, `bun`, `deno` and `node` from 22.18 read TypeScript themselves.
`ts_module` gives them the source:

```emela
app = ts_project("app")
ts_check(app)
app |> ts_module("main.ts") |> rolldown |> show_path
```

## Options

Each has a `_with`, which takes `TsOptions`: `args` are added to the command line, and `program` is another
name or path of the compiler.

A compiler always runs, and so do the steps after it, because nothing tells which other files it reads, or
which packages the program imports. With these in `reads`, they run when one of them, a source, the
tsconfig or the package.json has changed:

```emela
options = TsOptions(reads: [Contents("app/package-lock.json")], ..TS_OPTIONS)
ts_project("app") |> tsc_with(options) |> entry("main.js") |> rolldown |> show_path
```

Files that the tsconfig `extends`, a `.swcrc` and a configuration of Babel belong there as well. Nothing
checks that it is all.

See `examples/typescript`. The Pome is `github.com/emela-lang/cidery/presses/typescript`, and the README of
Cidery tells how to start.
