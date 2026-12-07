CXX = clang++
CXXFLAGS += -std=c++17 -Wall -Wextra -g
LDLIBS += -lsfml-graphics -lsfml-window -lsfml-system

SRCS = $(wildcard src/*.cpp)
HEADERS = $(wildcard src/*.h)

.PHONY: all clean
all: main

main: $(SRCS) $(HEADERS) Makefile
	$(CXX) $(CXXFLAGS) $(SRCS) -o $@ $(LDLIBS)

main-debug: $(SRCS) $(HEADERS) Makefile
	$(CXX) $(CXXFLAGS) -O0 $(SRCS) -o $@ $(LDLIBS)

clean:
	rm -f main main-debug
