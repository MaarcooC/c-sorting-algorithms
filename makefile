CC = gcc
CFLAGS_TEST = -Wall -Wextra -Iinclude
CFLAGS_BENCH = -O2 -Wall -Wextra -Iinclude

SRC = src/quadratic.c \
      src/utils.c \
      "src/Divide&Conquer.c" \
      src/data_structure.c \
      src/non_comparison.c

TEST_SRC = tests/tests.c
BENCH_SRC = bench.c

.PHONY: all test bench run-bench clean

all: test bench

test:
	$(CC) $(CFLAGS_TEST) $(SRC) $(TEST_SRC) -o run_tests
	./run_tests

bench:
	$(CC) $(CFLAGS_BENCH) $(SRC) $(BENCH_SRC) -o bench

run-bench: bench
	./bench > results.csv

clean:
	rm -f run_tests bench results.csv