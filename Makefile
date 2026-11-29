CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic -O2

TARGET  := students
SOURCES := src/main.cpp src/Student.cpp src/Player.cpp
HEADERS := src/Student.h src/Player.h

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $@

# Стартира програмата интерактивно
run: $(TARGET)
	./$(TARGET)

# Изпълнява контролния пример от документацията
example: $(TARGET)
	./$(TARGET) < examples/control_input.txt

# Сравнява изхода с очаквания резултат от контролния пример
test: $(TARGET)
	./$(TARGET) < examples/control_input.txt | diff -u examples/expected_output.txt - \
		&& echo "OK: изходът съвпада с контролния пример"

clean:
	rm -f $(TARGET)

.PHONY: all run example test clean
