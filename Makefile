CXX := clang++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wno-deprecated-declarations -O2
SFML_DIR := $(HOME)/Library/SFML-2.6.2
INCLUDES := -Iinclude -I$(SFML_DIR)/include
LDFLAGS := -L$(SFML_DIR)/lib -Wl,-rpath,$(SFML_DIR)/lib
LIBS := -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system

SRCS := $(wildcard src/*.cpp)
TARGET := flappybird

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) $(INCLUDES) $(LDFLAGS) $(LIBS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
