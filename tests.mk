
TESTS_EXECUTABLE := tests

TESTS_CXXFLAGS := $(CXXFLAGS) $(OPT_DEBUG) -g
TESTS_CPPFLAGS := -I$(INCLUDE_DIR) -I$(WAVPLUSPLUS_HEADER_PATH)
TESTS_LFLAGS := -L$(LIB_DIR)

TESTS_DIR := tests
TESTS_BUILD_DIR := $(TESTS_DIR)/build
TESTS_OBJ_DIR := $(TESTS_BUILD_DIR)/objects

TESTS_TARGET := $(TESTS_BUILD_DIR)/$(TESTS_EXECUTABLE)
TESTS_SOURCES := $(wildcard $(TESTS_DIR)/*.cpp)
TESTS_OBJECTS := $(addprefix $(TESTS_OBJ_DIR)/, $(notdir $(TESTS_SOURCES:.cpp=.o)))
TESTS_DEPENDENCY_FILES := $(TESTS_OBJECTS:.o=.d)

TESTS_LDLIBS := $(LDLIB_THIS_DEBUG)

#####################################################################################

.PHONY: debug-tests
debug-tests:
	@echo
	@echo TESTS_TARGET
	@echo $(TESTS_TARGET)
	@echo
	@echo TESTS_SOURCES
	@echo $(TESTS_SOURCES)
	@echo
	@echo TESTS_OBJECTS
	@echo $(TESTS_OBJECTS)
	@echo
	@echo TESTS_DEPENDENCY_FILES
	@echo $(TESTS_DEPENDENCY_FILES)
	@echo
	@echo TESTS_LDLIBS
	@echo $(TESTS_LDLIBS)
	@echo
#####################################################################################

-include $(TESTS_DEPENDENCY_FILES)

$(TESTS_TARGET): $(TESTS_OBJECTS) $(LIB_TARGET_DEBUG) $(COPIED_HEADERS) | $(TESTS_BUILD_DIR)
	$(CXX) $(TESTS_CXXFLAGS) $(TESTS_LDLIBS) $(TESTS_LFLAGS) $(TESTS_CPPFLAGS) $(TESTS_OBJECTS) -o $@

$(TESTS_OBJ_DIR)/%.o: $(TESTS_DIR)/%.cpp $(COPIED_HEADERS) | $(TESTS_OBJ_DIR)
	$(CXX) $(TESTS_CXXFLAGS) $(TESTS_CPPFLAGS) -c $< -o $@

$(TESTS_BUILD_DIR):
	mkdir -p $(TESTS_BUILD_DIR)

$(TESTS_OBJ_DIR):
	mkdir -p $(TESTS_OBJ_DIR)
