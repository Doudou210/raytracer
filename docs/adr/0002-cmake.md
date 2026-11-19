# 2. Use CMake and CTest

## Context

The project needs to configure and build C++ on multiple platforms and run tests. No alternative build or test runner has been specified.

## Decision

Use CMake to configure and build the project, and CTest to run its tests.

## Status

Accepted

## Consequences

The same project configuration supports builds on different platforms. Contributors must install CMake and a compatible compiler; tests must be rebuilt after code changes before running CTest.
