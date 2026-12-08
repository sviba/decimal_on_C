CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11 -pedantic

NAME = s21_decimal.a
SRC = s21_add_sub.c s21_mul.c s21_div.c s21_compare.c s21_other.c \
      s21_convert_int.c s21_convert_float.c s21_help.c
OBJ = $(SRC:%.c=build/obj/%.o)
TEST_SRC = $(wildcard tests/*.c)
CHECK_FLAGS = -lcheck -lsubunit -lm -lrt -lpthread
COV_DIR = build/coverage

.PHONY: all clean re test gcov_report

all: $(NAME)

$(NAME): $(OBJ) Makefile
	rm -f $(NAME)
	ar rcs $(NAME) $(OBJ)

build/obj/%.o: %.c s21_decimal.h s21_decimal_internal.h Makefile
	@mkdir -p build/obj
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

test: $(NAME)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) $(TEST_SRC) $(NAME) $(CHECK_FLAGS) -o test
	./test

gcov_report:
	rm -rf $(COV_DIR)
	mkdir -p $(COV_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) --coverage $(LDFLAGS) $(SRC) $(TEST_SRC) $(CHECK_FLAGS) -o $(COV_DIR)/test
	./$(COV_DIR)/test
	rm -rf report
	mkdir -p report
	gcovr -r . $(COV_DIR) --exclude 'tests/' --html-details -o report/index.html --print-summary

clean:
	rm -rf build report
	rm -f $(NAME) test test_coverage *.o *.gcda *.gcno *.gcov coverage.info

re: clean
	$(MAKE) all
