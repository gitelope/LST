
include Makefile.common

############ MAIN TARGETS ############

all: library library-debug tests examples newline

.PHONY: library
library:
	@echo
	@echo "STATIC LIBRARY"
	@echo "**************"
	make -f Makefile.library library

.PHONY: library-debug
library-debug:
	@echo
	@echo "STATIC LIBRARY (debug version)"
	@echo "******************************"
	make -f Makefile.library library-debug

.PHONY: tests
tests: library-debug
	@echo
	@echo "TESTS"
	@echo "*****"
	cd $(TEST_DIR) && make -f Makefile

.PHONY: examples
examples: library
	@echo
	@echo "EXAMPLES"
	@echo "********"
	cd $(EXAMPLE_DIR) && make -f Makefile

.PHONY: run-tests
run-tests: tests
	@echo
	@echo "Running tests..."
	@echo "****************"
	cd $(TEST_DIR) && make -f Makefile run-tests

.PHONY: run-examples
run-examples: examples
	@echo
	@echo "Running examples..."
	@echo "*******************"
	cd $(EXAMPLE_DIR) && make -f Makefile run-examples

.PHONY: newline
newline:
	@echo

.PHONY: debug-library
debug-library:
	make -f Makefile.library debug

.PHONY: clean
clean:
	cd $(TEST_DIR) && make -f Makefile clean
	cd $(EXAMPLE_DIR) && make -f Makefile clean
	make -f Makefile.library clean

######################################
