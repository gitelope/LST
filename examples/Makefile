
include ../Makefile.common

CXXFLAGS += $(OPT_RELEASE)

BUILD_DIR := build
OBJ_DIR := $(BUILD_DIR)/objects

SOURCES := $(wildcard *.cpp)
OBJECTS := $(addprefix $(OBJ_DIR)/, $(patsubst %.cpp, %.o, $(SOURCES)))
DEPENDENCY_FILES := $(addprefix $(OBJ_DIR)/, $(patsubst %.cpp, %.d, $(SOURCES)))

EXAMPLE_FILES := $(wildcard example_*.cpp)
EXAMPLE_TARGETS := $(addprefix $(BUILD_DIR)/, $(basename $(EXAMPLE_FILES)) )

# static library
CPPFLAGS := -I../$(INCLUDE_DIR) -I$(EXTERNAL_HEADER_PATH)
LFLAGS := -L../$(LIB_DIR) -L$(EXTERNAL_LIB_PATH)

.PHONY: examples
examples: $(OBJECTS) $(EXAMPLE_TARGETS) | $(BUILD_DIR)

.PHONY: run-examples
run-examples: examples
	cd $(BUILD_DIR) && find example_*  -type f -not -name "*.*" -exec ./{} \;

$(BUILD_DIR)/%: $(OBJ_DIR)/%.o $(OBJ_DIR)/helper_functions.o | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(LDLIBS) $(LFLAGS) $(CPPFLAGS) $< $(OBJ_DIR)/helper_functions.o -o $@

-include $(DEPENDENCY_FILES)

$(OBJ_DIR)/%.o: %.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)

.PHONY: debug
debug:
	@echo OBJ_DIR
	@echo $(OBJ_DIR)
	@echo
	@echo EXAMPLE_FILES
	@echo $(EXAMPLE_FILES)
	@echo
	@echo EXAMPLE_TARGET
	@echo $(EXAMPLE_TARGETS)
	@echo

