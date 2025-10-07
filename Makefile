CC=g++
FLAGS=-std=c++20 -Werror -Wall -Wextra

tests: //
	$(CC) $(FLAGS) // -o tests -lgtest -lgtest_main -lpthread

test:
	./tests

clean:
	rm -r -f tests *.o