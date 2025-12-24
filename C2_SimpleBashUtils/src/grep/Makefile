CC = gcc
CCFLAGS = -Wall -Wextra -Werror
all: s21_grep tests

s21_grep:
	$(CC) $(CCFLAGS) grep.c -o s21_grep

tests:
	$(CC) $(CCFLAGS) test_grep.c -o s21_test_grep
	./s21_test_grep

format_project:
	cppcheck --check-config --enable=all --suppress=missingIncludeSystem ../

clean:
	find ./../ -type f -name 's21_*'  			-delete
	find ./../ -type f -name '*.out'  			-delete
	find ./../ -type f -name '*.txt'  			-delete
