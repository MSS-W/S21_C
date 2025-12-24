CC=gcc
TEST_RUNNER=run_test
UNAME_S := $(shell uname -s)

FLAGS= -std=c11 -I./ -Wall -Werror -Wextra
TEST_FLAGS=-lcheck -lm -pthread 

ifeq ($(UNAME_S),Linux)
    TEST_FLAGS=-lcheck -lsubunit -lm -pthread -lrt
endif

ifeq ($(UNAME_S),Darwin)
    TEST_FLAGS=-lcheck -lm -pthread 
endif

ifeq ($(UNAME_S),Windows_NT)
    TEST_FLAGS=-lcheck -lsubunit -lm -pthread -lrt
endif

SRC_DIR=./func_decimal
TEST_DIR=./tests

SRC_C_FILES := $(shell find $(SRC_DIR) -name "s21_*.c")
TEST_C_FILES := $(shell find $(TEST_DIR) -name "test_*.c")

TEST_OBJECTS_DIR=./test/obj 
SRC_OBJECTS_DIR=./obj

all: s21_decimal.a test

rebuild: clean all 

s21_decimal.a: $(SRC_C_FILES)
	$(CC) $(FLAGS) -c $(SRC_C_FILES)
	ar -rcs s21_decimal.a s21_*.o
	ranlib s21_decimal.a

test: s21_decimal.a $(TEST_C_FILES)
	$(CC) --coverage s21_decimal.a -o $(TEST_RUNNER) $(TEST_C_FILES) $(SRC_C_FILES) $(TEST_FLAGS) $(FLAGS)

gcov_report:
	mkdir -p report 
	./$(TEST_RUNNER) 
	lcov -t "Report" -c -d ./ --output-file ./coverage.info
	genhtml ./coverage.info --output-directory ./report/
format: 
	find . -type f \( -name "*.c" -o -name "*.h" \) -print0 | xargs -0 clang-format -n --Werror

clean: 
	rm -rf *.a $(TEST_RUNNER) 
	rm -rf *.o
	rm -rf *.gcda 
	rm -rf *.gcno 
	rm -rf coverage.info 
	rm -rf report/ 
	rm -rf obj/ 