# c-sorting-algorithms

run tests
gcc -Wall -Wextra -Iinclude src/quadratic.c src/utils.c src/Divide\&Conquer.c src/data_structure.c src/non_comparison.c tests/tests.c -o run_tests && ./run_tests

run main
gcc -O2 -Iinclude src/quadratic.c src/utils.c src/Divide\&Conquer.c src/data_structure.c src/non_comparison.c bench.c -o bench
./bench > results.csv