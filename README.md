# Cidery

Build pipelines as [Emela](https://github.com/emela-lang/emela) programs.

- A step of a build is an effect: `EmelaCompile`, `JsBundle`
- A tool is a handler of it: `EmelaCli`, `Rolldown`, `Esbuild`
- A recipe is a fn, and its type lists the steps it uses

```emela
pub fn emela_to_js(source: Artifact) -> Artifact
  fails StepFailed
  uses { EmelaCompile, JsBundle } {
  emela <- EmelaCompile
  js <- JsBundle
  source |> emela.to_js |> js.bundle
}
```

The program that starts the recipe chooses the tools. The recipe does not change:

```emela
with Rolldown(program: "rolldown", minify: True, args: []) { build() }
with Esbuild(program: "esbuild", minify: True, args: []) { build() }
```

## Status

An experiment. It needs `Std.Command`, which no release of Emela has yet: build `emela` from the
branch `experimental/std-command`. It runs on JS and native.

Not there yet: a cache, showing the plan of a recipe without running it, steps for C, and
fetching the tools. `emela`, `rolldown` and `esbuild` are the ones on your PATH.

## Try it

```sh
cd examples/web
emela pome install
emela run -- rolldown    # prints the path of the bundle
emela run -- esbuild
```

## Adding a tool

Write a handler of the effect of the step. `Workspace` opens artifacts and gives a directory for
the output, and `Tool.run` starts a program and turns its failure into `StepFailed`. See
`src/js_bundle.emel`.

`Artifact` is opaque, and only `Workspace` opens it. A recipe without `Workspace` in its `uses`
cannot look at what a step made.

## Known limits

- The directory of a step's output is named after the command, not after the contents of its input.
  Building again overwrites it, and two builds of the same thing at the same time write to the same
  files.
- When a signal ends the build (Ctrl-C), a tool that is running is left running.
