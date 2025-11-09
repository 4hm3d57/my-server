CXX = g++

CXXFLAGS = -Wall -Wextra -std=c++17

INCLUDE_FILES = include

SRC_FILES = *.cpp

TARGET = http

all:
	$(CXX) $(CXXFLAGS) -I $(INCLUDE_FILES) $(SRC_FILES) -o $(TARGET)

run:
	./$(TARGET)

clean:
	rm -f $(TARGET)
