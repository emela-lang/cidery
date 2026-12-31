# Decisions

Why Cidery is as it is. The README tells what it does.

0001 to 0014 were written on 2026-12-21, from the commits and the pull requests of that time.

| | |
|---|---|
| [0001](0001-tools-are-handlers.md) | Steps are effects, and tools are handlers (superseded) |
| [0002](0002-a-pipeline-is-a-program.md) | A pipeline is a program, and a plan is the same program |
| [0003](0003-unknown-runs-again.md) | A step runs again when not all that it reads is known |
| [0004](0004-core-knows-no-tool.md) | `Cidery.Core` knows no tool and no language |
| [0005](0005-standard-output-is-the-result.md) | Standard output has only the result |
| [0006](0006-the-command-hands-over.md) | The command `cidery` builds a pipeline and becomes it |
| [0007](0007-artifacts-have-types.md) | What goes from one step to the next has a type |
| [0008](0008-generated-code-is-committed.md) | Generated code goes to the project with `write_to` |
| [0009](0009-tools-come-from-path.md) | Cidery does not install tools |
| [0010](0010-press.md) | A plugin of Cidery is called a press |
| [0011](0011-results-for-another-machine.md) | `.cidery` can go to another machine |
| [0012](0012-checks-go-on.md) | Checks go on after one has failed |
| [0013](0013-any-tool-with-an-artifact.md) | Any tool that takes or makes an artifact can be a step |
| [0014](0014-deploy-what-was-checked.md) | What is deployed is what was built and checked |
| [0015](0015-steps-are-functions.md) | Steps are functions, and only the core has effects |
| [0016](0016-commands-that-emela-has.md) | Cidery uses only what a release of Emela has (superseded) |
| [0017](0017-the-compiler-tells-what-it-read.md) | The compiler tells what it has read, and starts no other program |

## To add one

Write one when a later change could undo the decision without knowing why it was made. A bug that was
fixed, or a feature, is not one.

- The next number, and the headings of the others: Decision, Why, Not taken, Cost
- Only reasons that somebody had. If one is not known, say so
- A decision that no longer holds stays. Its status becomes `Superseded by`, with a link, and nothing else
  in it changes
