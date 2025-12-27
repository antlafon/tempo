# 1. Common compiler warnings/standards
COMMON_CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion \
                -Wsign-conversion -Wformat=2 -Wcast-qual -Wpointer-arith \
                -Wstrict-prototypes -Wlogical-op -Wduplicated-cond \
                -Wduplicated-branches -Wnull-dereference -Wjump-misses-init \
                -fanalyzer

# 2. Main Program Flags
CFLAGS_MAIN = $(COMMON_CFLAGS) $(shell pkg-config)
LFLAGS_MAIN = $(shell pkg-config)

# 3. Test Flags (Tap)
CFLAGS_TEST = $(COMMON_CFLAGS) $(shell pkg-config --cflags tap)
LFLAGS_TEST = $(shell pkg-config --libs tap)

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

test_timeseries.o: test_timeseries.c
	gcc $(CFLAGS_TEST) -c -o $@ $<

test_timeseries: test_timeseries.o timeseries.o datetime.o validation.o utils.o
	gcc -o $@ $^ $(LFLAGS_TEST)

clean:
	rm -f $(exec)
	rm -f test_datetime test_timeseries
	rm -f *.o

test: test_datetime test_timeseries
	./test_datetime
	./test_timeseries
