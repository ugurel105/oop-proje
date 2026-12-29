CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Iinclude
SRCS     := $(wildcard src/*.cpp)
TARGET   := program

UYE1_SRCS := src/Assessment.cpp src/Exam.cpp src/Homework.cpp src/Project.cpp \
             src/GradingPolicy.cpp src/LetterGrading.cpp src/PassFailGrading.cpp

.PHONY: all build run test clean

all: build

build: $(TARGET)

$(TARGET): main.cpp $(SRCS) $(wildcard include/*.h)
	$(CXX) $(CXXFLAGS) $(SRCS) main.cpp -o $(TARGET)

run: build
	./$(TARGET)

test:
	$(CXX) $(CXXFLAGS) $(UYE1_SRCS) tests/test_uye1.cpp -o test_uye1 && ./test_uye1
	$(CXX) $(CXXFLAGS) $(SRCS) tests/test_uye2.cpp -o test_uye2 && ./test_uye2
	$(CXX) $(CXXFLAGS) $(SRCS) tests/test_uye3.cpp -o test_uye3 && ./test_uye3
	rm -f test_uye1 test_uye2 test_uye3

clean:
	rm -f $(TARGET) test_uye1 test_uye2 test_uye3
