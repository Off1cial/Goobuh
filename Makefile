.PHONY: build build-release run run-release clean

build:
	cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
	cmake --build build

build-release:
	cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
	cmake --build build

run: build
	./bin/launcher

run-release: build-release
	./bin/launcher

clean:
	rm -rf build bin/*
