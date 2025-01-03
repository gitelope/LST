
include Makefile.common
include Makefile.library

############ MAIN TARGETS ############

.PHONY: all
all: library library-debug tests examples newline

.PHONY: tests
tests: library-debug
	cd $(TEST_DIR) && make -f Makefile

.PHONY: examples
examples: library
	cd $(EXAMPLE_DIR) && make -f Makefile

.PHONY: run-tests
run-tests: tests
	cd $(TEST_DIR) && make -f Makefile run-tests

.PHONY: run-examples
run-examples: examples
	cd $(EXAMPLE_DIR) && make -f Makefile run-examples

.PHONY: newline
newline:
	@echo

.PHONY: clean
clean: clean-library
	cd $(TEST_DIR) && make -f Makefile clean
	cd $(EXAMPLE_DIR) && make -f Makefile clean

######################################
