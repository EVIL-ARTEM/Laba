CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic $(shell pkg-config --cflags libpq)
LDLIBS = $(shell pkg-config --libs libpq)

all: autoparts

autoparts: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o autoparts $(LDLIBS)

clean:
	rm -f autoparts
