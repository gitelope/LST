
include ../Makefile.common

CXXFLAGS += $(OPT_RELEASE)

BUILD_DIR := build
EXAMPLE_FILES := $(wildcard example_*.cpp)

EXAMPLE_TARGETS := $(addprefix $(BUILD_DIR)/, $(basename $(EXAMPLE_FILES)) )

# static library
CPPFLAGS := -I../$(INCLUDE_DIR) -I$(EXTERNAL_HEADER_PATH)
LFLAGS := -L../$(LIB_DIR) -L$(EXTERNAL_LIB_PATH)

.PHONY: examples
examples: helper_functions.o $(BUILD_DIR) $(EXAMPLE_TARGETS)

.PHONY: run-examples
run-examples: examples
	cd $(BUILD_DIR) && find example_*  -type f -not -name "*.*" -exec ./{} \;

$(BUILD_DIR)/%: %.cpp helper_functions.o
	$(CXX) $(CXXFLAGS) $(LDLIBS) $(LFLAGS) $(CPPFLAGS) $< helper_functions.o -o $@

helper_functions.o: helper_functions.cpp
	$(CXX) $(CXXFLAGS) -c helper_functions.cpp

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)

.PHONY: debug
debug:
	@echo EXAMPLE_FILES
	@echo $(EXAMPLE_FILES)
	@echo
	@echo EXAMPLE_TARGET
	$(EXAMPLE_TARGETS)
	@echo

