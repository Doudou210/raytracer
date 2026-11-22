# Project instructions

From the repository root, use `make build`, `make run`, `make test`, and `make clean` in the dev container. For native Windows commands, see the README.

Architecture decisions are in `docs/adr/`. Read them before changing the build, tools, or test setup. Never go against an accepted ADR: to change a decision, write a new ADR with status Proposed and ask the user. Never set an ADR to Accepted.

The MIT License is in [LICENSE](LICENSE).

Put new classes in their concept folder under `src/` and their tests in the matching folder under `tests/`.

## How we work

- Write a failing test first, then add only enough code to make it pass.
- Derive expected values from the maths, not from running the code. Ask the user before changing what a failing test expects.
- Work one small step at a time and do only what the user asks.
- Keep C++ simple. Use advanced features only when requested.
- Do not build or run the project on the host. Use the dev container. The user runs `make test`.
