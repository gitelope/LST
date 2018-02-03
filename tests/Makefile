
include ../Makefile.common

OPT := -O0
CXXFLAGS += $(OPT) -g

# static library
LIB_DIR := ../$(LIB_DIR)
CPPFLAGS := -I$(LIB_DIR)
LFLAGS := -L$(LIB_DIR)

tests: tests.cpp
	$(CXX) $(CXXFLAGS) $(LDLIBS_DEBUG) $(LFLAGS) $(CPPFLAGS) $< -o $@

.PHONY: clean
clean:
	rm -f tests tests.d
	rm -rf tests.dSYM/