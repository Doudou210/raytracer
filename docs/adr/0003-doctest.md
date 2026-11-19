# 3. Use doctest

## Context

The project needs automated tests to support test-driven development. An alternative testing framework is Catch2.

## Decision

Use doctest to write and run C++ unit tests.

## Status

Accepted

## Consequences

Test cases and assertions support the project's TDD workflow. The first test-enabled configuration requires Git and internet access to download doctest, and new test files must be added to the CMake test target.
