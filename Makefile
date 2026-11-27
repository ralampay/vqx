.PHONY: all build run clean

all: build

build:
	cmake -S . -B build
	cmake --build build -j

run: build
	./build/vqx

clean:
	rm -rf build
