#Compiler settings
CXX = g++
CXXFLAGS = -Wall -g
INCLUDE_DIRS = -I./include -I./lib

#Project settings
TARGET = terminal_app
SRC_DIR = .
LIB_DIR = ./lib
OBJ_DIR = ./obj
INCLUDE_DIR = ./include

#Source files
MAIN_SRC = $(SRC_DIR)/main.cpp
LIB_SRC = $(wildcard $(LIB_DIR)/*.cpp)
ALL_SRC = $(MAIN_SRC) $(LIB_SRC)

#Object files
MAIN_OBJ = $(OBJ_DIR)/main.o
LIB_OBJ = $(LIB_SRC:$(LIB_DIR)/%.cpp=$(OBJ_DIR)/%.o)
ALL_OBJ = $(MAIN_OBJ) $(LIB_OBJ)

#Build target
$(TARGET): $(ALL_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "Build complete: $(TARGET)"

#Compile main.cpp
$(OBJ_DIR)/main.o: $(MAIN_SRC) | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDE_DIRS) -c $< -o $@

#Compile library source files
$(OBJ_DIR)/%.o: $(LIB_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDE_DIRS) -c $< -o $@

#Create object directory if it doesn't exist
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

#Clean up build files
clean:
	rm -rf $(OBJ_DIR) $(TARGET)
	@echo "Clean complete"

#Phony targets
.PHONY: clean

