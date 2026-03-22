CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

TARGET  = graph_solution_bin
SRCS    = main.cpp graph.cpp
OBJS    = $(SRCS:.cpp=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp graph.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
