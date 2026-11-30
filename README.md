# c-sorting-algorithms

run tests
gcc -Wall -Wextra -Iinclude src/quadratic.c src/utils.c src/Divide\&Conquer.c tests/tests.c -o run_tests && ./run_tests

run main
gcc -O2 -Iinclude src/quadratic.c src/utils.c src/Divide\&Conquer.c bench.c -o bench
./bench > docs/results.csv