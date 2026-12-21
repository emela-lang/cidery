# 0015. Steps are functions, and only the core has effects

Accepted · 2026-12-21 · #12. Replaces [0001](0001-tools-are-handlers.md)

## Decision

A tool is a function from an artifact to the next: `emela_js |> rolldown |> node([])`. `<tool>_with`
takes other options. Only `Local` is left in the `with`: how to run, and not what.

## Why

- Of nine roles, only two had more than one tool. The others were effects that nothing else could
  fill
- Options belonged to the handler. To change one, all had to be written, and a pipeline could not
  have two bundles with other options
- Plans, results that are kept and tests need only `Runner`

## Not taken

- One handler for all bundlers, which takes a record (#11). The options were wrapped twice, and
  esbuild took its usual options from rolldown
- Options as more items of the `with`, as in `with Rolldown, Unminified`. In the other order they
  are lost without a word

## Cost

- A function cannot leave the tool to the `with` of its caller. It takes the step as an argument
- Every step has `Workspace` in its `uses`, so the type of a function no longer tells that it does
  not look into files
