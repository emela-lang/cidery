# 0004. `Cidery.Core` knows no tool and no language

Accepted · 2026-12-20 · 3964835, 6b1fd5f

## Decision

Tools and languages are outside of `Cidery.Core`, Emela as well. A press in another Pome imports
only `Cidery.Core`. `test/presses_test.emel` checks both.

## Why

- `Cidery.Emela` has no privilege, so a press for another language can do all that it does

## Cost

- JS, protobuf, Vite and Cloudflare are Pomes of their own, which a project adds to its `Pome.toml`
