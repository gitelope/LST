
EXAMPLE_DIR := examples
EXAMPLE_BUILD_DIR := $(BUILD_DIR)/examples
EXAMPLE_OBJ_DIR := $(EXAMPLE_BUILD_DIR)/objects

EXAMPLE_CXXFLAGS := $(CXXFLAGS) $(OPT_RELEASE)

EXAMPLE_SOURCES := $(wildcard $(EXAMPLE_DIR)/*.cpp)
EXAMPLE_OBJECTS := $(addprefix $(EXAMPLE_OBJ_DIR)/, $(notdir $(EXAMPLE_SOURCES:.cpp=.o)))
EXAMPLE_DEPENDENCY_FILES := $(EXAMPLE_OBJECTS:.o=.d)

EXAMPLE_FILES := $(wildcard $(EXAMPLE_DIR)/example_*.cpp)
EXAMPLE_TARGETS := $(addprefix $(EXAMPLE_BUILD_DIR)/, $(basename  $(EXAMPLE_FILES:$(EXAMPLE_DIR)/%=%)))

EXAMPLE_CPPFLAGS := -I$(INCLUDE_DIR) -isystem$(PORTAUDIO_HEADER_PATH) -DLST_SOUND_FILES_DIR='"$(CURDIR)/$(EXAMPLE_DIR)/soundFiles"'
EXAMPLE_LFLAGS := -L$(LIB_DIR) -L$(PORTAUDIO_LIB_PATH)

EXAMPLE_LDLIBS := $(LDLIB_THIS) $(LDLIB_PORTAUDIO)

#####################################################################################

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

$(EXAMPLE_BUILD_DIR)/%: $(EXAMPLE_OBJ_DIR)/%.o $(EXAMPLE_OBJ_DIR)/helper_functions.o $(LIB_TARGET) | $(EXAMPLE_BUILD_DIR)
	$(CXX) $(EXAMPLE_CXXFLAGS) $< $(EXAMPLE_OBJ_DIR)/helper_functions.o -o $@ $(EXAMPLE_LFLAGS) $(EXAMPLE_LDLIBS)

$(EXAMPLE_OBJ_DIR)/%.o: $(EXAMPLE_DIR)/%.cpp | $(EXAMPLE_OBJ_DIR)
	$(CXX) $(EXAMPLE_CXXFLAGS) $(EXAMPLE_CPPFLAGS) -c $< -o $@

$(EXAMPLE_BUILD_DIR):
	mkdir -p $(EXAMPLE_BUILD_DIR)

$(EXAMPLE_OBJ_DIR):
	mkdir -p $(EXAMPLE_OBJ_DIR)

