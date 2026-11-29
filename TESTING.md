# Testing

Run the commands below from the repository root. The project uses CMake/CTest
for test execution and GoogleTest for C++ unit tests.

## Prerequisites

- CMake 3.16 or newer and a C++23-capable compiler.
- A build tool supported by CMake; the `make test` shortcut also requires Make.
- Git and network access for the initial download of GoogleTest v1.17.0.
- A Torch C++ distribution (LibTorch) that provides `TorchConfig.cmake`, required
  by the current top-level `CMakeLists.txt`.

If Torch is not already discoverable, configure its installation prefix first
(replace `/path/to/libtorch` with your installation):

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/libtorch
```

Alternatively, set `-DTorch_DIR=/path/to/directory/containing/TorchConfig.cmake`.
CMake caches these settings in `build`, so subsequent `make test` runs reuse
them. If configuration reports that `TorchConfig.cmake` cannot be found, install
LibTorch or correct this path before building.

## Run everything

Configure, build the application and unit test executable, and run all tests:

```sh
make test
```

The equivalent explicit commands are:

```sh
cmake -S . -B build
cmake --build build --parallel
(cd build && ctest --output-on-failure)
```

The current suite contains 11 tests: 10 CLI tests registered in
`tests/CMakeLists.txt` and one unit test in
`tests/unit/model/test_validator.cpp`. `tests/integration/CMakeLists.txt` is
currently empty; there is no additional integration suite to run.

## List or select tests

Build first with `make build` whenever source files change. CTest commands alone
run the existing binaries and do not rebuild them. The commands below use a
subshell to enter `build`, keeping your shell in the repository root afterward.

List all discovered tests without running them:

```sh
(cd build && ctest -N)
```

Run only the CLI tests:

```sh
(cd build && ctest --output-on-failure -R '^(mode_|model_)')
```

Run all current model-validator unit tests:

```sh
(cd build && ctest --output-on-failure -R '^ModelValidator\.')
```

Run a single test by its exact name:

```sh
(cd build && ctest --output-on-failure -R '^mode_video$')
(cd build && ctest --output-on-failure -R '^ModelValidator\.RejectsInvalidModel$')
```

The seven invalid CLI cases have CTest's `WILL_FAIL` property: a nonzero exit
status is expected and counts as a passing test. The CLI tests check exit
status, not output. Their `model.pt` argument is a placeholder; the current CLI
does not open the file or perform inference, so no real model, video input, or
camera is needed.

## Run unit tests directly

Build just the unit test executable and its dependencies:

```sh
cmake --build build --target vqx_unit_tests --parallel
```

List unit tests, run all unit tests, or select a suite or individual case:

```sh
./build/tests/unit/vqx_unit_tests --gtest_list_tests
./build/tests/unit/vqx_unit_tests
./build/tests/unit/vqx_unit_tests --gtest_filter='ModelValidator.*'
./build/tests/unit/vqx_unit_tests --gtest_filter='ModelValidator.RejectsInvalidModel'
```

`ModelValidator.RejectsInvalidModel` checks that `nonexistent.pt` is rejected.
Ensure no regular file with that name exists in the working directory used to
run the test (`build` for CTest, the repository root for the direct commands
above). The validator currently checks whether a path is a regular file; this
test does not validate model contents or Torch inference.

## Diagnose failures

Show commands and output for a selected test, including passing tests:

```sh
(cd build && ctest -V -R '^mode_video$')
```

Rerun only the tests that failed in the previous CTest run:

```sh
(cd build && ctest --rerun-failed --output-on-failure)
```

CTest also writes the most recent test log to
`build/Testing/Temporary/LastTest.log`.
