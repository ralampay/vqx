.PHONY: all build run clean

all: build

build:
	cmake -S . -B build
	cmake --build build -j

run: build
	./build/vqx

test: build
	cd build && ctest --output-on-failure

clean:
	rm -rf build
