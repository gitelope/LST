
EXAMPLE_DIR := examples
EXAMPLE_BUILD_DIR := $(EXAMPLE_DIR)/build
EXAMPLE_OBJ_DIR := $(EXAMPLE_BUILD_DIR)/objects

EXAMPLE_CXXFLAGS := $(CXXFLAGS) $(OPT_RELEASE)

EXAMPLE_SOURCES := $(wildcard $(EXAMPLE_DIR)/*.cpp)
EXAMPLE_OBJECTS := $(addprefix $(EXAMPLE_OBJ_DIR)/, $(notdir $(EXAMPLE_SOURCES:.cpp=.o)))
EXAMPLE_DEPENDENCY_FILES := $(EXAMPLE_OBJECTS:.o=.d)

EXAMPLE_FILES := $(wildcard $(EXAMPLE_DIR)/example_*.cpp)
EXAMPLE_TARGETS := $(addprefix $(EXAMPLE_BUILD_DIR)/, $(basename  $(EXAMPLE_FILES:$(EXAMPLE_DIR)/%=%)))

EXAMPLE_CPPFLAGS := -I$(INCLUDE_DIR) -I$(EXTERNAL_HEADER_PATH)
EXAMPLE_LFLAGS := -L$(LIB_DIR) -L$(EXTERNAL_LIB_PATH)

#####################################################################################
.PHONY: examples
examples: $(EXAMPLE_OBJECTS) $(EXAMPLE_TARGETS) | $(EXAMPLE_BUILD_DIR)

.PHONY: run-examples
run-examples: examples
	cd $(EXAMPLE_BUILD_DIR) && find example_*  -type f -not -name "*.*" -exec ./{} \;

.PHONY: clean-examples
clean-examples:
	rm -rf $(EXAMPLE_BUILD_DIR)

.PHONY: debug-examples
debug-examples:
	@echo
	@echo EXAMPLE_FILES
	@echo $(EXAMPLE_FILES)
	@echo
	@echo EXAMPLE_TARGETS
	@echo $(EXAMPLE_TARGETS)
	@echo
	@echo EXAMPLE_SOURCES
	@echo $(EXAMPLE_SOURCES)
	@echo
	@echo EXAMPLE_OBJECTS
	@echo $(EXAMPLE_OBJECTS)
	@echo
	@echo EXAMPLE_DEPENDENCY_FILES
	@echo $(EXAMPLE_DEPENDENCY_FILES)
	@echo
#####################################################################################

-include $(EXAMPLE_DEPENDENCY_FILES)

$(EXAMPLE_BUILD_DIR)/%: $(EXAMPLE_OBJ_DIR)/%.o $(EXAMPLE_OBJ_DIR)/helper_functions.o $(LIB_TARGET) $(COPIED_HEADERS) | $(EXAMPLE_BUILD_DIR)
	$(CXX) $(EXAMPLE_CXXFLAGS) $(LDLIBS) $(EXAMPLE_LFLAGS) $(EXAMPLE_CPPFLAGS) $< $(EXAMPLE_OBJ_DIR)/helper_functions.o -o $@

$(EXAMPLE_OBJ_DIR)/%.o: $(EXAMPLE_DIR)/%.cpp $(COPIED_HEADERS) | $(EXAMPLE_OBJ_DIR)
	$(CXX) $(EXAMPLE_CXXFLAGS) $(EXAMPLE_CPPFLAGS) -c $< -o $@

$(EXAMPLE_BUILD_DIR):
	mkdir -p $(EXAMPLE_BUILD_DIR)

$(EXAMPLE_OBJ_DIR):
	mkdir -p $(EXAMPLE_OBJ_DIR)

