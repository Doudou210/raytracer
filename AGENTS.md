# Project instructions

From the repository root, configure and build with `cmake --preset dev` and `cmake --build --preset dev`. Run with `./build/dev/raytracer` (Windows: `./build/dev/raytracer.exe`). Test with `ctest --preset dev`.

Architecture decisions are in `docs/adr/`. Read them before changing the build, tools, or test setup. Never go against an accepted ADR: to change a decision, write a new ADR with status Proposed and ask the user. Never set an ADR to Accepted.
