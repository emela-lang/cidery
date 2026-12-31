# CideryJs

The tools of JS in pipelines of [Cidery](../..): bundlers, hosts, and
modules of several compilers in one program.

```emela
import Cidery.Emela.{emela_js, emela_project}
import Cidery.Core.Local.{Local}
import Cidery.Core.Report.{show}
import CideryJs.Bundler.{rolldown}
import CideryJs.Host.{node}

fn main() {
  with Local() {
    emela_project("app") |> emela_js |> rolldown |> node([]) |> show
  }
}
```

## Files

`js_file("src/index.js")` starts a pipeline with an ES module that is there.

## Bundlers

`rolldown`, `esbuild`, `bun_build` and `webpack`, which needs webpack-cli, each make one ES module out of a
module and what it imports, with the bundler on your PATH. They minify. For other options, each has a
`_with`:

```emela
app |> esbuild_with(BundleOptions(minify: False, args: ["--sourcemap"], ..BUNDLE_OPTIONS))
```

`args` are added to the command line. `reads` is what the bundler reads because of them: files, such as
`Contents("rolldown.config.mjs")` for the one of `--config`, and environment variables, such as
`Variable("MODE")`. Without the files, it then always runs. Both are of `Cidery.Core.Options`.
`NODE_ENV`, `NODE_OPTIONS` and `NODE_PATH` are always looked at. `program` is `Some` of another name or
path of the bundler.

For another bundler, write a step with `bundled`. It has to find packages in `node_modules`. Rollup does so
only with a plugin: without it, it leaves the import in the bundle and reports success.

## Hosts

`node`, `bun` and `deno` run a module: `app |> node(["--port", "80"])`. `run_js(program, flags, module,
args)` is for other flags.

## Modules of several compilers

`with_module` of `CideryJs.Modules` gives a module to another one under the name of a package:

```emela
emela_project("app") |> emela_js |> with_module("greet", greet) |> rolldown |> show_path
```

The program finds the exports of `greet` with `import { f } from "greet"`, which in Emela is
`@external(js, "greet", "f")`. [cidery-mbt](https://github.com/Allianaab2m/cidery-mbt) has an example
with a module of MoonBit.

It gives the named exports, and not the default export. What it gave stays in `.cidery`, so a pipeline
that forgets `with_module` may still find the package there.

See the README of Cidery for how to start. The Pome is `github.com/emela-lang/cidery/presses/js`.
