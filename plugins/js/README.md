# CideryJs

The tools of JS in pipelines of [Cidery](../..): bundlers, hosts, and
modules of several compilers in one program.

```emela
import Cidery.Emela.{Emela, emela_js, emela_project}
import Cidery.Core.Local.{Local}
import Cidery.Core.Report.{show}
import CideryJs.Bundler.{Rolldown, bundle}
import CideryJs.Host.{Node, run_js}

fn main() {
  with Local, Emela, Rolldown, Node {
    emela_project("app") |> emela_js |> bundle |> run_js([]) |> show
  }
}
```

## Files

`js_file("src/index.js")` starts a pipeline with an ES module that is there.

## Bundlers

`bundle` makes one ES module out of a module and what it imports. The handler in the `with` is the
bundler, from your PATH:

| `with` | Other options |
|---|---|
| `Rolldown` | `RolldownCli(program:, minify:, args:, reads:)` |
| `Esbuild` | `EsbuildCli(program:, minify:, args:, reads:)` |
| `BunBuild` | `BunBuildCli(program:, minify:, args:, reads:)` |
| `Webpack`, with webpack-cli | `WebpackCli(program:, minify:, args:, reads:)` |

`args` are added to the command line. `reads` are the files that the bundler reads because of them, such
as the one of `--config`: without `reads`, it then always runs.

For another bundler, write a handler of `Bundler` with `bundle_with`. It has to find packages in
`node_modules`. Rollup does so only with a plugin: without it, it leaves the import in the bundle and
reports success.

## Hosts

`run_js` runs a module with `Node`, `Bun` or `Deno`. `HostCli(program:, flags:)` is for other flags.

## Modules of several compilers

`with_module` of `CideryJs.Modules` gives a module to another one under the name of a package:

```emela
emela_project("app") |> emela_js |> with_module("greet", greet) |> bundle |> show_path
```

The program finds the exports of `greet` with `import { f } from "greet"`, which in Emela is
`@external(js, "greet", "f")`. [cidery-mbt](https://github.com/Allianaab2m/cidery-mbt) has an example
with a module of MoonBit.

It gives the named exports, and not the default export. What it gave stays in `.cidery`, so a pipeline
that forgets `with_module` may still find the package there.

See the README of Cidery for how to start. The Pome is `github.com/emela-lang/cidery/plugins/js`.
