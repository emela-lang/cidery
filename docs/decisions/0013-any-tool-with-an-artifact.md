# 0013. Any tool that takes or makes an artifact can be a step

Accepted · 2026-12-21 · #8

## Decision

`tool` makes a step out of a command line, without a press. Commands that take nothing and make
nothing stay with mise or just.

## Why

- To write a press was the largest hurdle for one more tool
- Inputs and the output are words of the command line (`input`, `Out`), so neither can be left out
- Without an artifact there are no types and no plan, and Cidery would be one more runner of tasks

## Not taken

- Steps of any shell command

## Cost

- For tools that make one file. Those that make a directory, or write to standard output, are not
  there yet
