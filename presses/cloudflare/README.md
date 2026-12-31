# CideryCloudflare

[Cloudflare Workers](https://developers.cloudflare.com/workers/) in pipelines of [Cidery](../..), with
the command [`cf`](https://developers.cloudflare.com/cf/).

```emela
import Cidery.Emela.{emela_check, emela_js, emela_project}
import Cidery.Core.Checks.{check, checks, passed, proof}
import Cidery.Core.Local.{Local}
import CideryCloudflare.{deploy, worker_build}

fn main() {
  with Local() {
    checks(|| {
      app = emela_project(".")
      types = check("types", || emela_check(app))
      worker = check("worker", || app |> emela_js |> worker_build("."))
      _ = check("deploy", || passed(worker) |> deploy([proof(types)]))
    })
  }
}
```

| | Production | Preview |
|---|---|---|
| A program, `JsModule` | `worker_build(".")` | `worker_preview(".")` |
| The files of a site, `Site` | `site_build(".")` | `site_preview(".")` |
| Then | `deploy([proof(tests)])` | `deploy_preview("pr-12")` |

- The path is the directory with the `cloudflare.config.ts`
- `worker_build`, `worker_preview` and `site_build` need no account. What they made is what is deployed:
  nothing is bundled again
- A build for a Preview is of another type, so it does not go to production
- `deploy` takes the checks that have to pass before, as a `proof` of each. `deploy([])` is without any
- Both give a `Deployment(urls:)`. A plan deploys nothing, and its `urls` are empty

## The project

`cf` and `wrangler`, which bundles for it, belong in the `package.json` of the project, and have to be
installed, as with `npm ci`. `cf migrate` makes a `cloudflare.config.ts` of a `wrangler.toml`.

For a program, its `entrypoint` is what the pipeline made:

```ts
import { bindings, defineConfig } from "cf/config";

export default defineConfig(({ isPreview }) => ({
	worker: {
		name: "my-app",
		compatibilityDate: "2026-10-01",
		entrypoint: process.env.CIDERY_ENTRY ?? "target/emela/js/main.mjs",
		env: {
			DB: bindings.d1({ name: "my-app", id: isPreview ? "<TEST_ID>" : "<ID>" }),
		},
	},
}));
```

- Without `isPreview`, a Preview has the same resources as production, such as its database
- A Preview is public, unless Cloudflare Access is in front of it
- With a `build.command` in the `wrangler.config.ts`, `cf` runs that as well

`cf auth login`, or `CLOUDFLARE_API_TOKEN` in the environment, gives the account. A build
is deployed from `.cidery`, so a token in the `.env` of the project is not found.

## Options

`worker_build_with(module, ".", CfOptions(mode: Some("staging"), ..CF_OPTIONS))` takes the `--mode` of
`cf`. The other steps that build have a `_with` too, and a build is deployed with the options that it was
built with. `deploy_args` are arguments for a deployment to production, such as `--no-provision`, without which `cf` makes the resources
that have no id.

A build always runs, because nothing tells what `cloudflare.config.ts` reads. With all of it in `reads`, it
runs when one has changed: `reads: [Contents("cloudflare.config.ts"), Contents("package-lock.json")]`.

## Known limits

- `cf` writes a build to one place in the project. Two builds of the same project at the same time may take
  each other's
- `cf` does not tell whether a program has a `fetch`: a module without one is deployed too
- For a build of a Preview, the variable `CLOUDFLARE_PREVIEW_BUILD` is set, which the documentation of `cf`
  does not have. If a later `cf` ignores it, the step fails
- The settings of a `site_preview` are read when it is deployed
- Not here: secrets, migrations of D1, rollbacks, and a program with a site next to it

The Pome is `github.com/emela-lang/cidery/presses/cloudflare`. See the README of Cidery for how to start.
