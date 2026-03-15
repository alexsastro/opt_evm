CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
TARGET = knapsack
SOURCES = main.cpp Knapsack.cpp Item.cpp
OBJECTS = $(SOURCES:.cpp=.o)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)
