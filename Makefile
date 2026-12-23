CXX      := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -I..

SRC_DIR   := src
BUILD_DIR := build
TEST_DIR  := tests

# Library sources from this engine, plus the math engine's vec2d.
SRCS := $(shell find $(SRC_DIR) -name '*.cpp') \
        ../MathematicsEngine/src/algebra/vectors/vec2d.cpp
OBJS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(notdir $(SRCS)))

TEST_SRCS := $(shell find $(TEST_DIR) -name '*.cpp')
TEST_BIN  := $(BUILD_DIR)/run_tests

.PHONY: all test clean

all: $(OBJS)

test: $(TEST_BIN)
	./$(TEST_BIN)

$(TEST_BIN): $(TEST_SRCS) $(OBJS)
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/kinematics/%.cpp
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/vec2d.o: ../MathematicsEngine/src/algebra/vectors/vec2d.cpp
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)