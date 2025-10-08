CC=g++
FLAGS=-std=c++20 -Werror -Wall -Wextra -I$(BREW)/include
BREW= $(shell brew --prefix)
LIB_FLAGS=-lgtest -lpthread
LIBS=-L$(BREW)/lib

tests: tests/tests.cpp
	$(CC) $(FLAGS) tests/tests.cpp -o main $(LIB_FLAGS) $(LIBS)

test:
	./main

clean:
	rm -r -f tests *.o