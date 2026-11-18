# 4. Use Make for development shortcuts

## Context

The CMake and CTest commands are difficult to remember. Running those commands directly remains an alternative.

## Decision

Provide a Makefile with shortcuts for building, running, testing, and cleaning the development build. CMake and CTest remain responsible for the build and tests.

## Status

Accepted

## Consequences

The shortcuts are easier to remember, and run and test build the project first. Make is an additional tool and is not available by default on Windows; the existing CMake commands remain available.
