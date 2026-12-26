CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra

ifeq ($(OS),Windows_NT)
	TARGET := cplint.exe
	RM     := del /Q
else
	TARGET := cplint
	RM     := rm -f
endif

.PHONY: all test clean

all: $(TARGET)

$(TARGET): cplint.cpp
	$(CXX) $(CXXFLAGS) cplint.cpp -o $(TARGET)

test: $(TARGET)
	python tests/run_tests.py ./$(TARGET)

clean:
	$(RM) $(TARGET)
