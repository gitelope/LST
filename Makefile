
include Makefile.common
include Makefile.library
include Makefile.copy-headers
include tests/Makefile
include examples/Makefile

########################################################

.PHONY: library
library: copy-headers $(LIB_TARGET)

.PHONY: library-debug
library-debug: copy-headers $(LIB_TARGET_DEBUG)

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

.PHONY: clean
clean: clean-library clean-tests clean-examples

.PHONY: clean-library
clean-library:
	rm -rf $(LIB_DIR) $(INCLUDE_PARENT)

.PHONY: clean-examples
clean-examples:
	rm -rf $(EXAMPLE_BUILD_DIR)

.PHONY: clean-tests
clean-tests:
	rm -rf $(TESTS_BUILD_DIR)

