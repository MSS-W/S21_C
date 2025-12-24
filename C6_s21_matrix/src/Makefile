CC=gcc
CFLAGS=-std=c11 -Wall -Werror -Wextra -g

SOURCES=s21_matrix.c

OBJECTS=$(SOURCES:.c=.o)

OS = $(shell uname)

TEST_FILE_NAME = s21_matrix_test.c

ifeq ($(OS), Darwin)
	TEST_LIBS=-lcheck
else
	TEST_LIBS=-lcheck -lsubunit -pthread -lrt -lm
endif

all: test

s21_matrix.a: clean $(OBJECTS)
	ar -rcs s21_matrix.a $(OBJECTS)
	rm -f *.o

test: $(TEST_FILE_NAME) s21_matrix.a
	$(CC) $(CFLAGS) $(TEST_FILE_NAME) $(SOURCES) -o test $(TEST_LIBS) -L. --coverage
	./test

gcov_report: test
	lcov -t "test" -o test.info -c -d .
	genhtml -o report test.info
	open report/index.html

clean:
	rm -rf *.o *.a *.so *.gcda *.gcno *.gch rep.info *.html *.css test report *.txt test.info test.dSYM

format: 
	clang-format -n --style=google *.c *.h

rebuild: clean all

leaks:
ifeq ($(OS), Darwin)
	leaks --atExit -- test
else
	CK_FORK=no valgrind --vgdb=no --leak-check=full --show-leak-kinds=all --track-origins=yes --verbose --log-file=RESULT_VALGRIND.txt ./test
endif