CXX = g++
CXXFLAGS = -std=c++11 -O2 -Wall
TARGET = tsp
SOURCES = main.cpp TSPData.cpp TSPSolution.cpp TwoOpt.cpp ThreeOpt.cpp
HEADERS = Point.h TSPData.h TSPSolution.h LocalSearch.h TwoOpt.h ThreeOpt.h
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all clean
