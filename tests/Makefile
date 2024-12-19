
include ../Makefile.common

CXXFLAGS += $(OPT_DEBUG) -g

BUILD_DIR := build

# static library
CPPFLAGS := -I../$(INCLUDE_DIR)
LFLAGS := -L../$(LIB_DIR) -L$(EXTERNAL_LIB_PATH)

# DEFAULT TARGET
tests: tests.cpp TestLog.cpp helper_functions.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(LDLIBS_DEBUG) $(LFLAGS) $(CPPFLAGS) $^ -o $(BUILD_DIR)/$@

.PHONY: run-tests
run-tests: tests
	cd $(BUILD_DIR) && ./tests

#.PHONY: clean
#clean:
#	rm -rf tests *.d tests.dSYM/

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)
