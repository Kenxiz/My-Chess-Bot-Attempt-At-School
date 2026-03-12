# Use the g++ compiler available on CodeHS
CXX = g++

# -std=c++17: Required for modern features like std::optional
# -O3: Maximum safe optimization for blazing fast speed
# -Wall: Shows helpful warnings
CXXFLAGS = -std=c++17 -O3 -Wall

# Your converted C++ source files
SRCS = main.cpp constants.cpp core.cpp search.cpp pgn.cpp game.cpp

# Converts the .cpp list into a .o (object file) list
OBJS = $(SRCS:.cpp=.o)

# Name of the final executable (CodeHS expects 'main')
TARGET = main

# Default rule triggered when CodeHS runs 'make'
all: $(TARGET)

# Link all the compiled object files into the final executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Rule to compile each individual .cpp file into a .o file
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Useful for resetting the workspace
clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean