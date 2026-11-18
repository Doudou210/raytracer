.PHONY: build run test clean

build:
	cmake --preset dev
	cmake --build --preset dev

run: build
	./build/dev/raytracer

test: build
	ctest --preset dev

clean:
	cmake -E rm -rf build/dev
