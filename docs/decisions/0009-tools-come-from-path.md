# 0009. Cidery does not install tools

Accepted · 2026-12-21 · c9e9b34, 97679f7

## Decision

Cidery runs what is on PATH. Getting tools and choosing versions is for mise or another such
program. When a version changes, the step runs again.

## Why

- Not recorded. `cidery install`, with a `tools.toml`, a lock file and checksums, was there for a
  day and was taken out again

## Not taken

- `cidery install`

## Cost

- Two machines have the same versions only if the project sees to it, such as with a `mise.toml`
