CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
LDFLAGS = -lcheck -lm -lsubunit -lrt -pthread
GCOV_FLAGS = -fprofile-arcs -ftest-coverage

LIB_NAME = s21_matrix.a
TEST_NAME = s21_matrix_test
REPORT_DIR = report

SRC = s21_matrix.c
OBJ = $(SRC:.c=.o)
TEST_SRC = test.c

.PHONY: all clean test gcov_report s21_matrix.a clean_test

all: s21_matrix.a

s21_matrix.a: $(OBJ)
	ar rcs $@ $^
	ranlib $@

%.o: %.c s21_matrix.h
	$(CC) $(CFLAGS) -c $< -o $@

test: clean_test
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $(SRC) $(TEST_SRC) -o $(TEST_NAME) $(LDFLAGS)
	./$(TEST_NAME)

clean_test:
	rm -f $(TEST_NAME) *.gcda *.gcno

gcov_report: test
	lcov -t "s21_matrix_test" -o s21_matrix.info -c -d .
	genhtml -o $(REPORT_DIR) s21_matrix.info
	@echo "Отчёт создан в папке $(REPORT_DIR)/index.html"

clean:
	rm -f *.o *.a $(TEST_NAME) *.gcda *.gcno *.info
	rm -rf $(REPORT_DIR)