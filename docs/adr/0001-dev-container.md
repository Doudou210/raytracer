# 0001 — Dev Container

## Context

The team works on macOS, Linux, and Windows. Without a shared environment, each contributor installs the development tools independently. Differences in versions or configuration can lead to inconsistent builds.

Alternatives considered:

- **Local installation** — simple to set up, but tool versions may differ between machines.
- **Docker Compose** — provides a reproducible environment, but requires additional configuration.

## Decision

Use a Dev Container defined in `.devcontainer/` to provide a shared Linux development environment with GCC, CMake, and Ninja.

In VS Code, team members can use **Dev Containers: Reopen in Container** to work inside it.

## Status

Accepted

## Consequences

- Team members can use the same development environment across different host operating systems.
- A shared configuration reduces differences between builds and test results.
- Contributors need Docker and a compatible editor or tool.
- Builds inside the container and on the host must use separate build directories.
- The container configuration must be maintained as the project's tools evolve.
