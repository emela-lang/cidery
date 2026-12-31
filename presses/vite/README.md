# CideryVite

[Vite](https://vite.dev) in pipelines of [Cidery](../..).

```emela
import Cidery.Core.Local.{Local}
import Cidery.Core.Report.{show_path}
import CideryVite.{vite_build, vite_project}

fn main() {
  with Local() { vite_project("app") |> vite_build |> show_path }
}
```

- `vite_project` takes the directory of the index.html, which is the working directory or below it
- `vite_build` gives a `Site` of `Cidery.Core.Artifacts`: a directory with the files to serve

What the site is written in is up to the plugins in its `vite.config`. For an app of
[Zest](https://github.com/emela-lang/zest), that is `plugins: [zest()]`, which runs `emela build`: the
pipeline needs no step for it. The development server is `vite` itself.

`vite_build` runs the `vite` in the `node_modules` of the project, or else the one on your PATH. The packages
have to be installed, as with `npm ci`. `vite_build_with` takes other options.

It always runs, because nothing tells which files Vite and its plugins read. With all of them in `reads`,
it runs when one has changed:

```emela
options = ViteOptions(
  reads: [
    Directory("app/src"),
    Directory("app/public"),
    Contents("app/index.html"),
    Contents("app/vite.config.mjs"),
    Contents("app/package-lock.json"),
  ],
  ..VITE_OPTIONS,
)
vite_project("app") |> vite_build_with(options)
```

A `.env` file and the variables `VITE_*` belong there as well, and for Emela its `Pome.toml`, its
`Pome.lock` and `emela` itself, which `reads` cannot name: leave `reads` empty if that matters.

The Pome is `github.com/emela-lang/cidery/presses/vite`. See the README of Cidery for how to start.
