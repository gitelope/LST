
# Enable parallel builds by default
MAKEFLAGS += -j$(shell nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4) # Linux, macOS, fallback to 4 cores

include common.mk
include library.mk
include tests.mk
include examples.mk

########################################################

.PHONY: library
library: $(LIB_TARGET)

.PHONY: library-debug
library-debug: $(LIB_TARGET_DEBUG)

.PHONY: library-all
library-all: library library-debug

.PHONY: examples
examples: $(EXAMPLE_OBJECTS) $(EXAMPLE_TARGETS) | $(EXAMPLE_BUILD_DIR)

.PHONY: run-examples
run-examples: examples
	cd $(EXAMPLE_BUILD_DIR) && find example_*  -type f -not -name "*.*" -exec ./{} \;

.PHONY: tests
tests: $(TESTS_TARGET)

.PHONY: run-tests
run-tests: tests
	cd $(TESTS_BUILD_DIR) && ./tests

.PHONY: all
all: library library-debug tests examples

########################################################

.PHONY: docs
docs:
	doxygen Doxyfile && \
	open docs/html/index.html

########################################################

.PHONY: clean
clean: clean-library clean-tests clean-examples

.PHONY: clean-library
clean-library:
	rm -rf $(LIB_DIR)

.PHONY: clean-examples
clean-examples:
	rm -rf $(EXAMPLE_BUILD_DIR)

.PHONY: clean-tests
clean-tests:
	rm -rf $(TESTS_BUILD_DIR)

