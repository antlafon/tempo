.PHONY: build clean test test-bats test-libtap

exec = tempo

build:
	$(MAKE) build -C src
	mkdir -p bin
	cp src/$(exec) bin/$(exec)

test-bats: build
	$(MAKE) test -C bats

test-libtap:
	export DYLD_LIBRARY_PATH=$(shell pkg-config --variable=libdir tap):$$DYLD_LIBRARY_PATH; \
	export LD_LIBRARY_PATH=$(shell pkg-config --variable=libdir tap):$$LD_LIBRARY_PATH; \
	$(MAKE) test -C src

test: test-libtap test-bats

clean:
	$(MAKE) clean -C src
	rm -rf bin
