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

MOTION1D := $(BUILD)/examples/kinematics/motion1d
MOTION2D := $(BUILD)/examples/kinematics/motion2d
MOTION3D := $(BUILD)/examples/kinematics/motion3d

$(BUILD)/examples/kinematics/%.o: CXXFLAGS += $(shell pkg-config --cflags raylib)

$(MOTION1D) $(MOTION2D) $(MOTION3D): $(BUILD)/examples/kinematics/%: $(BUILD)/examples/kinematics/%.o $(LIB) $(MATH_LIB)
	$(CXX) $^ $(shell pkg-config --libs raylib) -o $@

.PHONY: motion1d motion2d motion3d
motion1d: $(MOTION1D)
	./$(MOTION1D)
motion2d: $(MOTION2D)
	./$(MOTION2D)
motion3d: $(MOTION3D)
	./$(MOTION3D)

MOON_VERLET := $(BUILD)/examples/dynamics/moon_orbit3d-verlet
MOON_EULER  := $(BUILD)/examples/dynamics/moon_orbit3d-euler

$(MOON_VERLET) $(MOON_EULER): $(BUILD)/examples/dynamics/%: $(BUILD)/examples/dynamics/%.o $(LIB) $(MATH_LIB)
	$(CXX) $^ $(shell pkg-config --libs raylib) -o $@

$(BUILD)/examples/dynamics/%.o: CXXFLAGS += $(shell pkg-config --cflags raylib)
.PHONY: moon_verlet moon_euler
moon_verlet: $(MOON_VERLET)
	./$(MOON_VERLET)
moon_euler: $(MOON_EULER)
	./$(MOON_EULER)

-include $(BUILD)/examples/dynamics/*.d

-include $(BUILD)/examples/dynamics/*.d
-include $(BUILD)/examples/kinematics/*.d

-include $(LIB_OBJS:.o=.d) $(TEST_OBJS:.o=.d)