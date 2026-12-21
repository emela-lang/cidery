# 0011. `.cidery` can go to another machine

Accepted · 2026-12-21 · #3, #4

## Decision

The key of a result has the contents of the tool and its `--version`, the platform, and the
environment variables that the press names. What is only true on one machine is in `.cidery/local`.

## Why

- The key had only the input, the command and `--version`. It missed another wrapper of Nix,
  `SDKROOT`, and another processor

## Cost

- Variables that no press names are not seen, nor the `node` that runs a bundler
- The keys are not cryptographic: take a `.cidery` only from where you would take an executable
