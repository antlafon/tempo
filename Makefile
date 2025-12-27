.PHONY: build clean test test-bats test-libtap

exec = tempo

# Delegate build to src directory
build:
	$(MAKE) build -C src
	mkdir -p bin
	cp src/$(exec) bin/$(exec)

# Run Bats tests
test-bats: build
	export DYLD_LIBRARY_PATH=$(shell pkg-config --variable=libdir jansson):$$DYLD_LIBRARY_PATH; \
	export LD_LIBRARY_PATH=$(shell pkg-config --variable=libdir jansson):$$LD_LIBRARY_PATH; \
	$(MAKE) test -C bats

# Run C Unit tests
test-libtap:
	export DYLD_LIBRARY_PATH=$(shell pkg-config --variable=libdir tap):$$DYLD_LIBRARY_PATH; \
	export LD_LIBRARY_PATH=$(shell pkg-config --variable=libdir tap):$$LD_LIBRARY_PATH; \
	$(MAKE) test -C src

# Run all tests
test: test-libtap test-bats

# Clean everything
clean:
	$(MAKE) clean -C src
	rm -rf bin