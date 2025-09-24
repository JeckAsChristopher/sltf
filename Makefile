# Compiler
CXX = g++
CXXFLAGS = -std=c++17 -Wall -O2

# Crypto++ library
LIBS = -lcryptopp

# Source files
SRC = main.cpp lock.cpp unlock.cpp aes_utils.cpp
OBJ = $(SRC:.cpp=.o)

# Output executable
TARGET = slt

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
