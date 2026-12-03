# Managing Dependencies

## How it works

| Approach | What it does | Current dependency |
| --- | --- | --- |
| `FetchContent` | Downloads source code during configuration and builds it with the project | GoogleTest v1.17.0 |
| `find_package` | Finds a dependency you have already installed; does not download it | LibTorch |

CMake reads these declarations and prepares the build. The root `Makefile`
provides shortcuts that call CMake to configure, build, and test the project.
Edit `CMakeLists.txt` to add dependencies, not generated build files.

## Install current dependencies

Run these commands from the repository root. On Ubuntu/Debian, install the tools:

```sh
sudo apt update
sudo apt install build-essential cmake git curl unzip ca-certificates
cmake --version
g++ --version
```

Use a C++23-capable compiler and CMake **3.20 or newer**. Although the project
lists 3.16 as its minimum, CMake introduced the C++23 standard setting in 3.20.
Dependencies may require newer versions. Git and network access are needed for
GoogleTest's initial download.

Download a stable LibTorch C++ archive using the
[PyTorch selector](https://pytorch.org/get-started/locally/). Choose CPU unless
GPU support is needed, and match your architecture and compiler compatibility.
Replace the URL below with the selected archive URL:

```sh
mkdir -p "$HOME/.local/opt"
curl -fL 'REPLACE_WITH_LIBTORCH_ARCHIVE_URL' -o /tmp/vqx-libtorch.zip
unzip /tmp/vqx-libtorch.zip -d "$HOME/.local/opt"
```

Assuming it extracts into `$HOME/.local/opt/libtorch`, configure the project:

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH="$HOME/.local/opt/libtorch"
```

`-S .` selects the source directory, `-B build` keeps generated files in `build/`,
and `-D` sets a configuration value. `CMAKE_PREFIX_PATH` tells `find_package`
where to search for installed libraries. Alternatively, specify the directory
containing `TorchConfig.cmake` directly:

```sh
cmake -S . -B build \
  -DTorch_DIR="$HOME/.local/opt/libtorch/share/cmake/Torch"
```

Adjust paths for your installation. Always use `-B build`; running `cmake .`
can overwrite the handwritten root Makefile. Configuration also fetches
GoogleTest into `build/_deps`, so no separate GoogleTest installation is needed.
LibTorch is currently required for configuration but is not yet linked or used
by the application.

## Add a dependency

The following examples add {fmt} to `vqx_core`. It is an example dependency,
not a current requirement. Choose **one** approach and put its snippet in the
top-level `CMakeLists.txt` after `add_library(vqx_core ...)`.

### FetchContent: download automatically

The project already has `include(FetchContent)`. Add:

```cmake
FetchContent_Declare(
  fmt
  GIT_REPOSITORY https://github.com/fmtlib/fmt.git
  GIT_TAG e69e5f977d458f2650bb346dadf2ad30c5320281 # 10.2.1
)
FetchContent_MakeAvailable(fmt)
target_link_libraries(vqx_core PRIVATE fmt::fmt)
```

`Declare` records the repository and version; `MakeAvailable` downloads the
sources and adds their build targets. Pin a release or commit instead of a
moving branch. This example pins 10.2.1, not necessarily the latest release.
The next configure command fetches it; the build command compiles it.

### find_package: install separately

Instead of the FetchContent example, install the development package:

```sh
sudo apt install libfmt-dev
```

Then add:

```cmake
find_package(fmt CONFIG REQUIRED)
target_link_libraries(vqx_core PRIVATE fmt::fmt)
```

`CONFIG` looks for the package's CMake configuration file; `REQUIRED` stops
configuration if it is missing. For a custom installation, pass its prefix via
`CMAKE_PREFIX_PATH`; multiple prefixes use a quoted semicolon-separated list,
such as `-DCMAKE_PREFIX_PATH="/path/to/libtorch;/path/to/fmt"`.

Both approaches need `target_link_libraries` to connect the dependency to the
code using it. A target such as `fmt::fmt` supplies library and header settings.
Use `PRIVATE` when only implementation files need it. Use `PUBLIC` when public
headers expose the dependency and consumers also need those settings.
For CLI-only code, link to `vqx`; for tests, link to `vqx_unit_tests` in
`tests/unit/CMakeLists.txt`.

## Everyday commands

After initial setup or a dependency declaration change:

```sh
cmake -S . -B build
cmake --build build --parallel
(cd build && ctest --output-on-failure)
```

CMake caches installation paths in `build/`, so subsequent commands reuse them.
The root Makefile provides these shortcuts:

```sh
make build   # Configure and build
make test    # Configure, build, and run tests
make clean   # Delete build/, cached paths, and fetched sources
```

To upgrade a fetched dependency, change its `GIT_TAG`, then configure, build,
and test again. For an installed dependency, install the new version and update
its cached path if necessary. After `make clean`, repeat configuration with the
LibTorch path; GoogleTest must be downloaded again. External installations are
not removed by cleaning. If Torch cannot be found, check `CMAKE_PREFIX_PATH`
or `Torch_DIR`; if fetching fails, check Git and network access.

See [TESTING.md](TESTING.md) for test selection, and the official guides for
[CMake dependencies](https://cmake.org/cmake/help/latest/guide/using-dependencies/index.html),
[LibTorch installation](https://docs.pytorch.org/cppdocs/installing.html), and
[{fmt} integration](https://fmt.dev/latest/get-started/).
