# 1. Common compiler warnings/standards (from your uploaded file)
COMMON_CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion \
                -Wsign-conversion -Wformat=2 -Wcast-qual -Wpointer-arith \
                -Wstrict-prototypes -Wlogical-op -Wduplicated-cond \
                -Wduplicated-branches -Wnull-dereference -Wjump-misses-init \
                -fanalyzer

# 2. Main Program Flags (ONLY Jansson)
CFLAGS_MAIN = $(COMMON_CFLAGS) $(shell pkg-config --cflags jansson)
LFLAGS_MAIN = $(shell pkg-config --libs jansson)

# 3. Test Flags (Tap AND Jansson)
CFLAGS_TEST = $(COMMON_CFLAGS) $(shell pkg-config --cflags tap jansson)
LFLAGS_TEST = $(shell pkg-config --libs tap jansson)

exec = tempo
objects = datetime.o timeseries.o utils.o validation.o

.PHONY: build clean test

build: $(exec)

$(exec): $(exec).o $(objects)
	gcc -o $@ $^ $(LFLAGS_MAIN)

$(exec).o: $(exec).c
	gcc $(CFLAGS_MAIN) -c -o $@ $<

$(objects): %.o: %.c %.h
	gcc $(CFLAGS_MAIN) -c -o $@ $<

test_datetime.o: test_datetime.c
	gcc $(CFLAGS_TEST) -c -o $@ $<

test_datetime: test_datetime.o datetime.o validation.o utils.o
	gcc -o $@ $^ $(LFLAGS_TEST)

clean:
	rm -f $(exec)
	rm -f *.o
	rm -f test_datetime

test: test_datetime
	./test_datetime