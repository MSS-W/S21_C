CC = gcc
CCFLAGS = -Wall -Wextra -Werror

all: s21_cat tests

s21_cat:
	$(CC) $(CCFLAGS) cat.c -o s21_cat

tests:
	$(CC) $(CCFLAGS) test_cat.c -o s21_test_cat
	./s21_test_cat

format_project:
	cppcheck --check-config --enable=all --suppress=missingIncludeSystem ../

clean:
	find ./../ -type f -name 's21_*'  			-delete
	find ./../ -type f -name '*.out'  			-delete
	find ./../ -type f -name '*.txt'  			-delete
