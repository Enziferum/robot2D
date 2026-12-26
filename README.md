# Robot2D

[Application callbacks, frame timing and migration](docs/application-loop.md)

<img align="right" src="https://github.com/Enziferum/robot2D/blob/dev/logo/logo.png" alt="logo" width="128"/>

Windows / Linux: ![Build Status](https://github.com/Enziferum/robot2D/actions/workflows/ci.yml/badge.svg) \
MacOS: Temporary not supported due to OpenGL max version 4.1 \
\
Robot2D - C++ 2D Engine. Graphics Api is OpenGL 4.5 only.
\
In current version 0.8(W.I.P) support platforms are: Windows / Linux / MacOS ?.
\
Primary focus is fully work with project as `Engine` in editor way only. It's means Engine will be private as core 
of editor.
\
Development plan: [Project roadmap](docs/project-roadmap.md) ·
[0.8–1.0 release goals](docs/release-roadmap.md) ·
[GitHub task board](https://github.com/users/Enziferum/projects/5).
Core/ECS, Render, Editor and runtime share this plan and release milestones.

\
Project's idea - learning, have fun and sometimes make games on it :) 


## Structure
 - Engine - robot2D's core, developing as framework. Can be using standalone like [SFML](https://github.com/SFML/SFML).
 - Editor - robot2D's editor, developing around engine framework. UI is simular to popular projects to be intuitive.
 - Sandbox - robot2D's experiment lab to work on new features or some extra stuff.

Code Guards
-------

[![CodeFactor](https://www.codefactor.io/repository/github/enziferum/robot2d/badge)](https://www.codefactor.io/repository/github/enziferum/robot2d)
<!--- TODO(a.raag) check correctness 
[![BCH compliance](https://bettercodehub.com/edge/badge/Enziferum/robot2D?branch=dev)](https://bettercodehub.com/)
-->
-------

## Requirements
   * C++17 support compiler
   * CMake 3.21+
   * Python 3.6 (for automatic build / install deps)
   * [Mono](https://www.mono-project.com/download/stable/)

## How-to
 - Install C++17 compiler
 - Install CMake
 - Install Python 3.6+
 - Install Mono
 - Run:
```shell
  git clone 
  cd robot2D
  # install deps
  sudo (For *nix) python scripts/install_deps.py
  cmake -B build/ -G "YOUR_GENERATOR" -DCMAKE_BUILD_TYPE=Debug/Release -DRB2D_## (see cmake/Options.cmake)
  # remove target run_all_tests if you don't want build tests
  cmake --build build --config Debug/Release --target robot2D-editor --target run_all_tests -- -j (1 to YOUR_CPU_SUPPORT)
  # if you want run tests
  ctest --output-junit engine_tests.xml --output-on-failure --test-dir build/tests
```
 - Your output will be inside `build` folder.

## Editor regression tests

Enable `RB2D_BUILD_EDITOR_TESTS=ON`, build `robot2D-editor-test-suite`, then run:

```shell
ctest --test-dir build -L headless --no-tests=error --output-on-failure
```

Scene integration tests use a hidden OpenGL 4.5 context and are enabled separately
with `RB2D_EDITOR_GRAPHICS_TESTS=ON` (`ctest --test-dir build -L graphics`).
See [editor test setup, coverage and manual UI checks](docs/editor-testing.md).

## CI reports

GitHub Actions → **Engine Build** → select a run → **Summary** shows test results
and failure details for Linux/Windows. **Artifacts** contains JUnit XML and full
build/test logs (`test-report-<runner>`, retained for 14 days).
See [CI setup and local reproduction](docs/ci.md).
