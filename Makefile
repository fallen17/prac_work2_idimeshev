TARGET = cryptoPractice

CXX = g++

CXXFLAGS = -std=c++17 -Wall -Iinclude
LDFLAGS = -lgmpxx -lgmp

SRC_DIR = src
SOURCES = main.cpp $(wildcard $(SRC_DIR)/*.cpp)

OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)
	rm -f step1.bin step2.bin step3.bin decrypted_*

re: clean all

.PHONY: all clean re