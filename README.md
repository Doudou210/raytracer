# Raytracer

A student C++ project. For now, this repository contains only a Hello World
program and tests; raytracing will be implemented later.

## Build strategy

We use **C++17**, **CMake 3.21+**, and **CTest + doctest**. CMake supports native
GCC, Clang, and MSVC builds. The `dev` preset uses Ninja and a Debug build.
The optional dev container supplies the same Linux toolchain to everyone,
regardless of their host OS. No raytracing or graphics dependencies are needed.

## Option 1: Dev container

1. Install and start Docker (Docker Desktop with Linux containers on Windows/macOS).
2. Open this repository in VS Code with the **Dev Containers** extension installed.
3. Run **Dev Containers: Reopen in Container** from the command palette.
4. Run the commands below in the container's terminal, from the repository root.

The container installs GCC, CMake, Ninja, Git, and GDB. An editor with support
for `.devcontainer/devcontainer.json` can use the same configuration.
Keep container builds separate from host builds: if you already configured
`build/dev` on your host, remove that generated directory before configuring
inside the container (and vice versa).

```sh
cmake --preset dev
cmake --build --preset dev
./build/dev/raytracer
ctest --preset dev
```

Expected program output:

```text
Hello, World!
```

The first configure downloads doctest **v2.4.12** from GitHub and requires Git
and internet access. Subsequent builds reuse it in the build directory.

## Option 2: Native build

Install a C++17 compiler, CMake 3.21+, Ninja, and Git:

| Platform | Toolchain |
| --- | --- |
| Ubuntu 24.04 | `sudo apt-get install build-essential cmake ninja-build git` |
| macOS | Install Xcode command line tools with `xcode-select --install`; with Homebrew installed, run `brew install cmake ninja` |
| Windows | Install Visual Studio Build Tools with **Desktop development with C++**, CMake, Ninja, and Git; use **Developer PowerShell for VS** so MSVC is on PATH |

Run the same configure, build, and test commands as above. On Windows, run
the executable using `./build/dev/raytracer.exe`.

If you prefer Visual Studio's generator instead of Ninja, use a separate
build directory from Developer PowerShell:

```powershell
cmake -S . -B build/vs -DBUILD_TESTING=ON
cmake --build build/vs --config Debug
./build/vs/Debug/raytracer.exe
ctest --test-dir build/vs -C Debug --output-on-failure
```

To build only the demo without downloading the test framework:

```sh
cmake -S . -B build/demo -DBUILD_TESTING=OFF
cmake --build build/demo --config Debug
```

For single-configuration generators the executable is `build/demo/raytracer`
(with `.exe` on Windows); Visual Studio places it in `build/demo/Debug/`.

## Short commands

In the dev container, run these commands from the repository root:

```sh
make build  # configure and build
make run    # build and run
make test   # build and run tests
make clean  # remove build/dev
```

The first build after `make clean` downloads doctest again. On native Windows,
Make is not installed by default; use the CMake and CTest commands above.

## Tests and TDD

[doctest](https://github.com/doctest/doctest/tree/v2.4.12) provides assertions and
test cases. CTest runs both the unit-test executable and a Hello World smoke
test. Application logic lives in `raytracer_core` so tests exercise the same
code as the executable.

Use the **red → green → refactor** cycle:

1. **Red:** Add a test for the next behavior in `tests/greeting_test.cpp`.
   Build and run tests; confirm the new test fails for the expected reason.
2. **Green:** Implement the smallest change that makes it pass.
3. **Refactor:** Improve the code while keeping all tests passing.

For a practice cycle, change the expected greeting in the existing test to
`Hello, raytracer!`, build, and observe the failure. Then update `greeting()`
to match and update the CLI smoke-test expectation in `CMakeLists.txt`.

Run this after each change (tests do not rebuild the code automatically):

```sh
cmake --build --preset dev
ctest --preset dev
```

Run just the unit tests with `ctest --preset dev -R unit_tests`.
New test files must be added to `add_executable(raytracer_tests ...)` in
`CMakeLists.txt`; keep `DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN` in only one file.
Tests return a nonzero exit code on failure, suitable for CI. The included
GitHub Actions workflow builds and tests on Linux, macOS, and Windows.

## Layout

```text
.devcontainer/         Linux development environment
include/raytracer/     Public headers
src/                  Library implementation and demo entry point
tests/                Unit tests
docs/                 Project documentation
CMakeLists.txt        Targets and test registration
CMakePresets.json     Shared configure/build/test commands
```

Build outputs stay in the ignored `build/` directory. Personal CMake presets
can go in the ignored `CMakeUserPresets.json`.

References: [CMake presets](https://cmake.org/cmake/help/latest/manual/cmake-presets.7.html)
and [doctest documentation](https://github.com/doctest/doctest/blob/v2.4.12/doc/markdown/readme.md).

## Project goals

- Build a scene from geometry, materials, and lighting.
- Trace rays through the scene to determine visible surfaces and lighting.
- Render the result to an image.

## License

See [LICENSE](LICENSE) for the MIT License.
