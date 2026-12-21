# 0014. What is deployed is what was built and checked

Accepted · 2026-12-21 · #9

## Decision

The press for Cloudflare deploys a build that is there (`cf deploy --prebuilt`). `deploy` takes a
`Proof` of each check, and a build for a Preview has another type than one for production.

## Why

- Nothing is bundled again after the checks
- To deploy without checks has to be written: `deploy([])`
- To mix up a Preview and production is a type error

## Not taken

- wrangler

## Cost

- It has not been tried with a real deployment
