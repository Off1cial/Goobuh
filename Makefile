.PHONY: build build-release run run-release clean

build:
	cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
	cmake --build build -j$(nproc)

build-release:
	cmake -S . -B build-release -G Ninja -DCMAKE_BUILD_TYPE=Release
	cmake --build build-release -j$(nproc)

run: build
	./bin/launcher -shinyballs

run-release: build-release
	./bin/launcher

clean:
	rm -rf build build-release bin/*