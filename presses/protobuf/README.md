# CideryProtobuf

[Protocol Buffers](https://protobuf.dev) in pipelines of [Cidery](../..).

```emela
import Cidery.Emela.{Emela, emela_format}
import Cidery.Core.Generated.{write_to}
import Cidery.Core.Local.{Local}
import CideryProtobuf.{Buf, proto_module, protoc_emela}

fn main() {
  with Local, Emela, Buf {
    proto_module("proto") |> protoc_emela("Pb") |> emela_format |> write_to("app/src/pb")
  }
}
```

- `proto_module` takes the directory that the imports in the `.proto` files start from
- `protoc_emela(module)` generates Emela with
  [protoc-gen-emela](https://github.com/Allianaab2m/protoc-gen-emela). `module` is the name of the
  directory that the code goes to: `Pb` for `src/pb`
- `protoc(plugin, options)` is for another plugin, such as `protoc-gen-es`

`Buf` runs `buf generate`, which starts the plugin: both have to be on PATH. The `mise.toml` of
`examples/protobuf` gets them with [mise](https://mise.jdx.dev). `BufCli(program:, args:, reads:)` takes
other options. `buf` does not run when the `.proto` files, the options, `buf` and the plugin are the same.
`reads` is for a `buf.yaml` in a directory above, without which `buf` then always runs:
`[Contents("buf.yaml"), Directory("other")]`, with all the directories that it names. The effect `Protoc` is for a handler of another compiler.

The Pome is `github.com/emela-lang/cidery/presses/protobuf`. See the README of Cidery for how to start.
