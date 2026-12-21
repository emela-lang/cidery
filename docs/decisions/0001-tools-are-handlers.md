# 0001. Steps are effects, and tools are handlers

Superseded by [0015](0015-steps-are-functions.md) · 2026-12-20 · 48dc41d

## Decision

A step such as `bundle` is an effect. The `with` names the handler that does it, such as `Rolldown`.

## Why

- A pipeline is written without the names of the tools, so another handler replaces a tool
- What a step made is opaque, and only `Workspace` opens it. A plan or a cache can be added later
  without breaking pipelines

## Cost

- See 0015 for what it cost
