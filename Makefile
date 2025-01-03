
include Makefile.common
include Makefile.library
include tests/Makefile

############ MAIN TARGETS ############

.PHONY: all
all: library library-debug tests examples newline

.PHONY: examples
examples: library
	cd $(EXAMPLE_DIR) && make -f Makefile

.PHONY: run-examples
run-examples: examples
	cd $(EXAMPLE_DIR) && make -f Makefile run-examples

.PHONY: newline
newline:
	@echo

.PHONY: clean
clean: clean-library clean-tests
	cd $(EXAMPLE_DIR) && make -f Makefile clean

######################################
