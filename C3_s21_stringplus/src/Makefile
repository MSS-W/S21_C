FLAGS = -Wall -Werror -Wextra -std=c11
TEST_FLAGS = -std=c11 -w
LIB = -lcheck -lsubunit -L. s21_string.a -lm
GCOV_FLAGS = -fprofile-arcs -ftest-coverage
C_FILE = s21_string.c s21_sprintf.c s21_sscanf.c s21_special.c
OBJECT = s21_string.o s21_sprintf.o s21_sscanf.o s21_special.o
TEST_FILES = s21_string_test.c s21_sprintf_test.c s21_sscanf_test.c s21_special_test.c

# Директории
BUILD_DIR = build
REPORT_DIR = report
BIN_DIR = bin
LEAK_BUILD_DIR = leak_build
LEAK_BIN_DIR = leak_bin

# Объектные файлы с путями
OBJ = $(addprefix $(BUILD_DIR)/, $(OBJECT))
C_OBJ = $(addprefix $(BUILD_DIR)/, $(C_FILE:.c=.o))
LEAK_OBJ = $(addprefix $(LEAK_BUILD_DIR)/, $(OBJECT))

# Проверка наличия valgrind
VALGRIND := $(shell command -v valgrind 2> /dev/null)

ifeq ($(shell uname), Darwin)
    LIB += -lsubunit
    OPEN_CMD = open
    VALGRIND_FLAGS = --tool=memcheck --leak-check=full --show-leak-kinds=all --track-origins=yes --verbose
else
    OPEN_CMD = xdg-open
    VALGRIND_FLAGS = --tool=memcheck --leak-check=full --show-leak-kinds=all --track-origins=yes --verbose
endif

all: check_deps s21_string.a test gcov_report

check_deps:
	@command -v gcc > /dev/null || (echo "Error: gcc is not installed. Please install it." && exit 1)
	@command -v lcov > /dev/null || (echo "Error: lcov is not installed. Please install it." && exit 1)
	@command -v genhtml > /dev/null || (echo "Error: genhtml is not installed. Please install it." && exit 1)
	@ldconfig -p | grep libsubunit > /dev/null || (echo "Error: libsubunit is not installed. Please install it (e.g., 'sudo apt install libsubunit-dev')." && exit 1)

# Создание директорий если их нет
$(BUILD_DIR) $(REPORT_DIR) $(BIN_DIR) $(LEAK_BUILD_DIR) $(LEAK_BIN_DIR):
	@mkdir -p $@

# Основная статическая библиотека (без gcov)
s21_string.a: $(BUILD_DIR) $(OBJ)
	ar rcs s21_string.a $(OBJ)

# Статическая библиотека для проверки утечек (без gcov)
s21_string_leak.a: $(LEAK_BUILD_DIR) $(LEAK_OBJ)
	ar rcs s21_string_leak.a $(LEAK_OBJ)

# Компиляция объектных файлов для основной библиотеки
$(BUILD_DIR)/%.o: %.c
	gcc $(FLAGS) -c $< -o $@

# Компиляция объектных файлов для проверки утечек (без gcov)
$(LEAK_BUILD_DIR)/%.o: %.c
	gcc $(FLAGS) -c $< -o $@

# Обычные тесты
test: $(BIN_DIR) s21_string.a
	gcc $(TEST_FLAGS) s21_string_test.c -o $(BIN_DIR)/s21_string_test.o $(LIB)
	./$(BIN_DIR)/s21_string_test.o
	gcc $(TEST_FLAGS) s21_sprintf_test.c -o $(BIN_DIR)/s21_sprintf_test.o $(LIB)
	./$(BIN_DIR)/s21_sprintf_test.o
	gcc $(TEST_FLAGS) s21_sscanf_test.c -o $(BIN_DIR)/s21_sscanf_test.o $(LIB)
	./$(BIN_DIR)/s21_sscanf_test.o
	gcc $(TEST_FLAGS) s21_special_test.c -o $(BIN_DIR)/s21_special_test.o $(LIB)
	./$(BIN_DIR)/s21_special_test.o

# Проверка утечек памяти для всех тестов
leak_check: $(LEAK_BIN_DIR) s21_string_leak.a
	@if [ -z "$(VALGRIND)" ]; then \
		echo "Error: valgrind not found. Please install it:"; \
		if [ "$$(uname)" = "Darwin" ]; then \
			echo "  brew install valgrind"; \
		else \
			echo "  sudo apt install valgrind"; \
		fi; \
		exit 1; \
	fi
	@echo "========================================"
	@echo "Checking memory leaks for s21_string_test..."
	@echo "========================================"
	gcc $(TEST_FLAGS) s21_string_test.c -o $(LEAK_BIN_DIR)/s21_string_test.o -lcheck -lsubunit -L. s21_string_leak.a -lm
	$(VALGRIND) $(VALGRIND_FLAGS) ./$(LEAK_BIN_DIR)/s21_string_test.o
	@echo "========================================"
	@echo "Checking memory leaks for s21_sprintf_test..."
	@echo "========================================"
	gcc $(TEST_FLAGS) s21_sprintf_test.c -o $(LEAK_BIN_DIR)/s21_sprintf_test.o -lcheck -lsubunit -L. s21_string_leak.a -lm
	$(VALGRIND) $(VALGRIND_FLAGS) ./$(LEAK_BIN_DIR)/s21_sprintf_test.o
	@echo "========================================"
	@echo "Checking memory leaks for s21_sscanf_test..."
	@echo "========================================"
	gcc $(TEST_FLAGS) s21_sscanf_test.c -o $(LEAK_BIN_DIR)/s21_sscanf_test.o -lcheck -lsubunit -L. s21_string_leak.a -lm
	$(VALGRIND) $(VALGRIND_FLAGS) ./$(LEAK_BIN_DIR)/s21_sscanf_test.o
	@echo "========================================"
	@echo "Checking memory leaks for s21_special_test..."
	@echo "========================================"
	gcc $(TEST_FLAGS) s21_special_test.c -o $(LEAK_BIN_DIR)/s21_special_test.o -lcheck -lsubunit -L. s21_string_leak.a -lm
	$(VALGRIND) $(VALGRIND_FLAGS) ./$(LEAK_BIN_DIR)/s21_special_test.o

# Проверка утечек памяти для конкретного теста
leak_string: $(LEAK_BIN_DIR) s21_string_leak.a
	@if [ -z "$(VALGRIND)" ]; then \
		echo "Error: valgrind not found. Please install it:"; \
		if [ "$$(uname)" = "Darwin" ]; then \
			echo "  brew install valgrind"; \
		else \
			echo "  sudo apt install valgrind"; \
		fi; \
		exit 1; \
	fi
	gcc $(TEST_FLAGS) s21_string_test.c -o $(LEAK_BIN_DIR)/s21_string_test.o -lcheck -lsubunit -L. s21_string_leak.a -lm
	$(VALGRIND) $(VALGRIND_FLAGS) ./$(LEAK_BIN_DIR)/s21_string_test.o

leak_sprintf: $(LEAK_BIN_DIR) s21_string_leak.a
	@if [ -z "$(VALGRIND)" ]; then \
		echo "Error: valgrind not found. Please install it:"; \
		if [ "$$(uname)" = "Darwin" ]; then \
			echo "  brew install valgrind"; \
		else \
			echo "  sudo apt install valgrind"; \
		fi; \
		exit 1; \
	fi
	gcc $(TEST_FLAGS) s21_sprintf_test.c -o $(LEAK_BIN_DIR)/s21_sprintf_test.o -lcheck -lsubunit -L. s21_string_leak.a -lm
	$(VALGRIND) $(VALGRIND_FLAGS) ./$(LEAK_BIN_DIR)/s21_sprintf_test.o

leak_sscanf: $(LEAK_BIN_DIR) s21_string_leak.a
	@if [ -z "$(VALGRIND)" ]; then \
		echo "Error: valgrind not found. Please install it:"; \
		if [ "$$(uname)" = "Darwin" ]; then \
			echo "  brew install valgrind"; \
		else \
			echo "  sudo apt install valgrind"; \
		fi; \
		exit 1; \
	fi
	gcc $(TEST_FLAGS) s21_sscanf_test.c -o $(LEAK_BIN_DIR)/s21_sscanf_test.o -lcheck -lsubunit -L. s21_string_leak.a -lm
	$(VALGRIND) $(VALGRIND_FLAGS) ./$(LEAK_BIN_DIR)/s21_sscanf_test.o

leak_special: $(LEAK_BIN_DIR) s21_string_leak.a
	@if [ -z "$(VALGRIND)" ]; then \
		echo "Error: valgrind not found. Please install it:"; \
		if [ "$$(uname)" = "Darwin" ]; then \
			echo "  brew install valgrind"; \
		else \
			echo "  sudo apt install valgrind"; \
		fi; \
		exit 1; \
	fi
	gcc $(TEST_FLAGS) s21_special_test.c -o $(LEAK_BIN_DIR)/s21_special_test.o -lcheck -lsubunit -L. s21_string_leak.a -lm
	$(VALGRIND) $(VALGRIND_FLAGS) ./$(LEAK_BIN_DIR)/s21_special_test.o

# Отчёт покрытия
gcov_report: $(BUILD_DIR) $(REPORT_DIR) $(BIN_DIR)
	@echo "Compiling with gcov flags..."
	gcc $(GCOV_FLAGS) $(FLAGS) -c $(C_FILE)
	mv *.o $(BUILD_DIR)/
	mv *.gcno $(BUILD_DIR)/
	
	@echo "Creating test binaries with gcov..."
	gcc $(GCOV_FLAGS) $(TEST_FLAGS) -o $(BIN_DIR)/s21_string_test $(BUILD_DIR)/s21_string.o $(BUILD_DIR)/s21_sprintf.o $(BUILD_DIR)/s21_sscanf.o $(BUILD_DIR)/s21_special.o s21_string_test.c -lcheck -lsubunit -lm
	gcc $(GCOV_FLAGS) $(TEST_FLAGS) -o $(BIN_DIR)/s21_sprintf_test $(BUILD_DIR)/s21_string.o $(BUILD_DIR)/s21_sprintf.o $(BUILD_DIR)/s21_sscanf.o $(BUILD_DIR)/s21_special.o s21_sprintf_test.c -lcheck -lsubunit -lm
	gcc $(GCOV_FLAGS) $(TEST_FLAGS) -o $(BIN_DIR)/s21_sscanf_test $(BUILD_DIR)/s21_string.o $(BUILD_DIR)/s21_sprintf.o $(BUILD_DIR)/s21_sscanf.o $(BUILD_DIR)/s21_special.o s21_sscanf_test.c -lcheck -lsubunit -lm
	gcc $(GCOV_FLAGS) $(TEST_FLAGS) -o $(BIN_DIR)/s21_special_test $(BUILD_DIR)/s21_string.o $(BUILD_DIR)/s21_sprintf.o $(BUILD_DIR)/s21_sscanf.o $(BUILD_DIR)/s21_special.o s21_special_test.c -lcheck -lsubunit -lm
	
	@echo "Running tests..."
	./$(BIN_DIR)/s21_string_test
	./$(BIN_DIR)/s21_sprintf_test
	./$(BIN_DIR)/s21_sscanf_test
	./$(BIN_DIR)/s21_special_test
	
	mv *.gcda $(BUILD_DIR)/
	
	@echo "Generating coverage report..."
	cd $(BUILD_DIR) && gcov s21_string.c s21_sprintf.c s21_sscanf.c s21_special.c
	lcov --capture --directory $(BUILD_DIR) --output-file $(REPORT_DIR)/coverage.info
	genhtml $(REPORT_DIR)/coverage.info --output-directory $(REPORT_DIR)

	@echo "========================================"
	@echo "Coverage report generated in $(REPORT_DIR)/index.html"
	@echo "To view it, you can use: cat $(REPORT_DIR)/index.html"
	@echo "========================================"

clean:
	rm -f s21_string.a s21_string_leak.a
	rm -rf $(BUILD_DIR) $(REPORT_DIR) $(BIN_DIR) $(LEAK_BUILD_DIR) $(LEAK_BIN_DIR)

rebuild: clean all

format: 
	clang-format -i *.c
	clang-format -i *.h

# Псевдонимы для удобства
memory_check: leak_check
valgrind: leak_check
leak: leak_check