
include ../Makefile.common

OPT := -O0
CXXFLAGS += $(OPT) -g

BUILD_DIR := build
TEST_TARGET := $(BUILD_DIR)/tests

# static library
LIB_DIR := ../$(LIB_DIR)
CPPFLAGS := -I$(LIB_DIR)
LFLAGS := -L$(LIB_DIR)

.PHONY: tests
tests: $(TEST_TARGET)

$(TEST_TARGET): tests.cpp TestLog.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(LDLIBS_DEBUG) $(LFLAGS) $(CPPFLAGS) $^ -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)
