CXX = clang++
CXXFLAGS += -std=c++17 -Wall -Wextra -g
LDLIBS += -lsfml-graphics -lsfml-window -lsfml-system

SRCS = $(wildcard src/*.cpp)
HEADERS = $(wildcard src/*.h)
SRCS_TEST = $(filter-out src/main.cpp src/AffichageSFML.cpp src/AffichageConsole.cpp,$(SRCS))

.PHONY: all test clean
all: main

main: $(SRCS) $(HEADERS) Makefile
	$(CXX) $(CXXFLAGS) $(SRCS) -o $@ $(LDLIBS)

main-debug: $(SRCS) $(HEADERS) Makefile
	$(CXX) $(CXXFLAGS) -O0 $(SRCS) -o $@ $(LDLIBS)

test: test-jeu
	./test-jeu

test-jeu: tests/test_jeu.cpp $(SRCS_TEST) $(HEADERS) Makefile
	$(CXX) $(CXXFLAGS) -Isrc tests/test_jeu.cpp $(SRCS_TEST) -o $@

clean:
	rm -f main main-debug test-jeu
