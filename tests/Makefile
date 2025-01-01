
include ../Makefile.common

CXXFLAGS += $(OPT_DEBUG) -g

BUILD_DIR := build
OBJ_DIR := $(BUILD_DIR)/objects

SOURCES := $(wildcard *.cpp)
OBJECTS := $(addprefix $(OBJ_DIR)/, $(patsubst %.cpp, %.o, $(SOURCES)))
DEPENDENCY_FILES := $(addprefix $(OBJ_DIR)/, $(patsubst %.cpp, %.d, $(SOURCES)))

TESTS_TARGET := $(BUILD_DIR)/tests

# static library
CPPFLAGS := -I../$(INCLUDE_DIR)
LFLAGS := -L../$(LIB_DIR) -L$(EXTERNAL_LIB_PATH)

# DEFAULT TARGET
.PHONY: tests
tests: $(TESTS_TARGET)

$(TESTS_TARGET): $(OBJECTS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(LDLIBS_DEBUG) $(LFLAGS) $(CPPFLAGS) $^ -o $@

-include $(DEPENDENCY_FILES)

$(OBJ_DIR)/%.o: %.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@ # add -MP?

.PHONY: run-tests
run-tests: tests
	cd $(BUILD_DIR) && ./tests

#.PHONY: clean
#clean:
#	rm -rf tests *.d tests.dSYM/

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR) $(OBJECTS) $(DEPENDENCY_FILES) $(TESTS_TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)