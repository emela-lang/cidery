# 0007. What goes from one step to the next has a type

Accepted · 2026-12-21 · 306c8b7, #6, #9

## Decision

`JsModule`, `Executable`, `WasmComponent`, `Site` and the types of the presses are different types.
A pipeline starts with a function that looks at the path, such as `emela_project`.

## Why

- Steps in the wrong order are a type error
- A wrong path is refused before a tool starts

## Not taken

- One `source` for files of every kind

## Cost

- A type of its own needs an `impl` of `Artifact`
