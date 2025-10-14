CXX      ?= g++
CXXFLAGS ?= -std=c++20 -Wall -Wextra -Werror

SRC      := tests/tests.cpp src/TokenParser.cpp
BIN      := main

UNAME_S  := $(shell uname -s 2>/dev/null || echo Windows)

ifeq ($(UNAME_S),Darwin)                           # macOS
  BREW_PREFIX := $(shell brew --prefix googletest 2>/dev/null)
  ifneq ($(BREW_PREFIX),)
    GTEST_CFLAGS ?= -I$(BREW_PREFIX)/include
    GTEST_LIBS   ?= -L$(BREW_PREFIX)/lib -lgtest -lpthread
  endif
else ifneq (,$(findstring MINGW,$(UNAME_S)))       # Windows MSYS2/MinGW
  GTEST_CFLAGS ?= -I/mingw64/include
  GTEST_LIBS   ?= -L/mingw64/lib -lgtest -lgtest_main -lwinpthread
else                                               # Linux

  ifneq ($(shell pkg-config --exists gtest && echo yes),)
    GTEST_CFLAGS ?= $(shell pkg-config --cflags gtest)
    GTEST_LIBS   ?= $(shell pkg-config --libs gtest) -lgtest_main
  else
    GTEST_CFLAGS ?= -I/usr/include
    GTEST_LIBS   ?= -L/usr/local/lib -lgtest -lgtest_main -lpthread
  endif
endif

.PHONY: all test clean
all: $(BIN)

$(BIN): $(SRC)
	$(CXX) $(CXXFLAGS) $(GTEST_CFLAGS) $^ -o $@ $(GTEST_LIBS)

test: $(BIN)
	./$(BIN)

clean:
	$(RM) -f $(BIN) *.o