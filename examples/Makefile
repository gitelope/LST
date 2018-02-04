
include ../Makefile.common

OPT := -O3
CXXFLAGS += $(OPT)

BUILD_DIR := build
EXAMPLE_FILES := $(wildcard *.cpp)

EXAMPLE_TARGETS := $(addprefix $(BUILD_DIR)/, $(basename $(EXAMPLE_FILES)) )

# static library
CPPFLAGS := -I../$(INCLUDE_DIR)
LFLAGS := -L../$(LIB_DIR)

.PHONY: examples
examples: $(BUILD_DIR) $(EXAMPLE_TARGETS)

.PHONY: run-examples
run-examples: examples
	cd build && find example_*  -type f -not -name "*.*" -exec ./{} \;

$(BUILD_DIR)/%: %.cpp
	$(CXX) $(CXXFLAGS) $(LDLIBS) $(LFLAGS) $(CPPFLAGS) $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)

.PHONY: debug
debug:
	@echo EXAMPLE_FILES $(EXAMPLE_FILES)
	@echo EXAMPLE_TARGET $(EXAMPLE_TARGETS)

