CXX      := clang++
CXXFLAGS := -std=c++20 -Wall -Wextra -g -MMD -MP -Iinclude -I../MathematicsEngine/include
BUILD    := build
LIB      := $(BUILD)/libphysicsengine.a

MATH_DIR := ../MathematicsEngine
MATH_LIB := $(MATH_DIR)/build/libmathengine.a

LIB_SRCS  := $(shell find src -name '*.cpp')
TEST_SRCS := $(shell find tests -name '*_tests.cpp')

LIB_OBJS  := $(LIB_SRCS:%.cpp=$(BUILD)/%.o)
TEST_OBJS := $(TEST_SRCS:%.cpp=$(BUILD)/%.o)
TEST_BINS := $(TEST_SRCS:%.cpp=$(BUILD)/%)

.PHONY: all lib test clean mathlib
all: lib $(TEST_BINS)
lib: $(LIB)

mathlib:
	$(MAKE) -C $(MATH_DIR) lib

$(MATH_LIB): mathlib

$(LIB): $(LIB_OBJS)
	@mkdir -p $(dir $@)
	ar rcs $@ $^

$(TEST_BINS): $(BUILD)/%: $(BUILD)/%.o $(LIB) $(MATH_LIB)
	$(CXX) $< $(LIB) $(MATH_LIB) -o $@

$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

test: all
	@for t in $(TEST_BINS); do echo "== $$t"; ./$$t || exit 1; done

clean:
	rm -rf $(BUILD)

BOUNCE := $(BUILD)/examples/bounce

$(BUILD)/examples/bounce.o: CXXFLAGS += $(shell pkg-config --cflags raylib)

$(BOUNCE): $(BUILD)/examples/bounce.o $(LIB) $(MATH_LIB)
	$(CXX) $^ $(shell pkg-config --libs raylib) -o $@

.PHONY: bounce
bounce: $(BOUNCE)
	./$(BOUNCE)

-include $(BUILD)/examples/bounce.d

-include $(LIB_OBJS:.o=.d) $(TEST_OBJS:.o=.d)