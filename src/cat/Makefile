CC = gcc
FLAGS = -Wall -Wextra -Werror -std=c11
RM = rm -rf

EXE_NAME = s21_cat

DIR = ./
SOURCES = $(wildcard $(DIR)*.c)
OBJECTS = $(patsubst %.c, %.o, $(SOURCES))

all: $(EXE_NAME)

$(EXE_NAME): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@

%.o: %.c
	$(CC) $(FLAGS) -c $< -o $@

test: clean $(EXE_NAME)
	chmod +x *.sh
	./tests.sh

rebuild: clean all

clean:
	$(RM) $(EXE_NAME)
	$(RM) $(OBJECTS)
	$(RM) *.log

clang:
	cp ../../materials/linters/.clang-format ./
	clang-format -n $(DIR)*.c *.h
	$(RM) .clang-format

clangi:
	cp ../../materials/linters/.clang-format ./
	clang-format -i $(DIR)*.c *.h
	$(RM) .clang-format

val: clean $(EXE_NAME)
	chmod +x *.sh
	./test_leaks.sh

cpp:
	cppcheck --enable=all --check-config --suppress=missingIncludeSystem $(shell find . -name "*.c")
	cppcheck --enable=all --check-config --suppress=missingIncludeSystem $(shell find . -name "*.h")
