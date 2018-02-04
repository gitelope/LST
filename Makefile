
include Makefile.common

EXAMPLE_SUBDIR = examples
TEST_SUBDIR = tests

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
	cd $(TEST_SUBDIR) && make -f Makefile

.PHONY: examples
examples: library
	@echo
	@echo "EXAMPLES"
	@echo "********"
	cd $(EXAMPLE_SUBDIR) && make -f Makefile

.PHONY: run-tests
run-tests: tests
	@echo
	@echo "Running tests..."
	cd $(TEST_SUBDIR)/build && ./tests

.PHONY: run-examples
run-examples: examples
	@echo
	@echo "Running examples..."
	cd $(EXAMPLE_SUBDIR)/build && find example_*  -type f -not -name "*.*" -exec ./{} \;

.PHONY: newline
newline:
	@echo

.PHONY: debug
debug:
#	@echo $(OBJECT_TARGET)

.PHONY: clean
clean:
	cd $(TEST_SUBDIR) && make -f Makefile clean
	cd $(EXAMPLE_SUBDIR) && make -f Makefile clean
	make -f Makefile.library clean

######################################
