
include ../Makefile.common

OPT := -O0
CXXFLAGS += $(OPT) -g

# static library
CPPFLAGS := -I../$(INCLUDE_DIR)
LFLAGS := -L../$(LIB_DIR)

tests: tests.cpp TestLog.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(LDLIBS_DEBUG) $(LFLAGS) $(CPPFLAGS) $^ -o $@

.PHONY: run-tests
run-tests: tests
	./tests

.PHONY: clean
clean:
	rm -rf tests *.d tests.dSYM/

