CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -Werror -Iinclude

SRC_DIR = src
OBJ_DIR = obj

TARGET = chronicle

SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))

all: $(TARGET)

$(TARGET): $(OBJS)
    $(CXX) $(CXXFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
    @mkdir -p $(OBJ_DIR)
    $(CXX) $(CXXFLAGS) -c $< -o $@

clean:
    rm -rf $(OBJ_DIR) $(TARGET)