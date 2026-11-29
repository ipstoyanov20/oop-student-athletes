CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic -O2

TARGET  := students
SOURCES := src/main.cpp src/Student.cpp src/Player.cpp
HEADERS := src/Student.hpp src/Player.hpp

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $@

run: $(TARGET)
	./$(TARGET)

example: $(TARGET)
	./$(TARGET) < examples/control_input.txt

test: $(TARGET)
	./$(TARGET) < examples/control_input.txt | diff -u examples/expected_output.txt - \
		&& echo "OK: изходът съвпада с контролния пример"

clean:
	rm -f $(TARGET)

.PHONY: all run example test clean
