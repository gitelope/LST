
include Makefile.common
include Makefile.library
include tests/Makefile
include examples/Makefile

######################################
.PHONY: all
all: library library-debug tests examples newline

.PHONY: newline
newline:
	@echo

.PHONY: clean
clean: clean-library clean-tests clean-examples
######################################
