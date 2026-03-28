CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -pedantic
TARGET = program
SRCS = main.cpp
HEADERS = common.hpp dynamic_array.hpp vector.hpp matrix.hpp gauss.hpp lu.hpp experiments.hpp utils.hpp

all: $(TARGET)

$(TARGET): $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET) all

clean:
	rm -f $(TARGET)

.PHONY: all run clean
