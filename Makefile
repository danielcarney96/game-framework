clean:
	@rm -rf build

build:
	@mkdir -p build && cd build && cmake .. && cmake --build .

rebuild: clean build

run:
	@./build/app

.PHONY: build clean rebuild run
