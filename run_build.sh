cmake -S . -B build-local \
  -DCMAKE_BUILD_TYPE=Debug \
  -DBUILD_TESTING=OFF \
  -DVQX_WITH_TORCH=OFF

cmake --build build-local --parallel 2
