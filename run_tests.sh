echo "Building with BUILD_TESTING=ON"
cmake -S . -B build-local -DBUILD_TESTING=ON

echo "Building artifacts..."
cmake --build build-local --parallel 2

echo "Running tests..."
ctest --test-dir build-local --output-on-failure
