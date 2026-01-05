
LIB_CPPFLAGS := -I$(INCLUDE_DIR) -I$(PORTAUDIO_HEADER_PATH) -I$(WAVPLUSPLUS_HEADER_PATH)

LIB_OBJ_DIR := $(LIB_DIR)/objects/release
LIB_OBJ_DIR_DEBUG := $(LIB_DIR)/objects/debug

# generate lists of object files going into archives
LIB_CPP_FILES := $(sort $(notdir $(shell find $(SOURCE_DIR) -name '*.cpp')))
LIB_OBJ_TARGET := $(addprefix $(LIB_OBJ_DIR)/,$(addsuffix .o,$(basename $(LIB_CPP_FILES))))
LIB_OBJ_TARGET_DEBUG := $(addprefix $(LIB_OBJ_DIR_DEBUG)/,$(addsuffix _debug.o,$(basename $(LIB_CPP_FILES))))

########################################################

.PHONY: debug-library
debug-library:
	@echo
	@echo LIB_CPPFLAGS
	@echo $(LIB_CPPFLAGS)
	@echo
	@echo LIB_CPP_FILES
	@echo $(LIB_CPP_FILES)
	@echo
	@echo LIB_OBJ_TARGET
	@echo $(LIB_OBJ_TARGET)
	@echo
	@echo LIB_OBJ_TARGET_DEBUG
	@echo $(LIB_OBJ_TARGET_DEBUG)
	@echo
	@echo LIB_TARGET
	@echo $(LIB_TARGET)
	@echo
	@echo LIB_TARGET_DEBUG
	@echo $(LIB_TARGET_DEBUG)

########################################################

# CREATE RELEASE STATIC LIBRARY
$(LIB_TARGET): $(LIB_OBJ_TARGET) | $(LIB_DIR)
	@echo
	ar rcs $(LIB_TARGET) $(LIB_OBJ_TARGET)

# CREATE DEBUG STATIC LIBRARY
$(LIB_TARGET_DEBUG): $(LIB_OBJ_TARGET_DEBUG) | $(LIB_DIR)
	@echo
	ar rcs $(LIB_TARGET_DEBUG) $(LIB_OBJ_TARGET_DEBUG)

# COMPILE DEBUG OBJECT FILES
$(LIB_OBJ_DIR_DEBUG)/%_debug.o: $(SOURCE_DIR)/*/*/%.cpp
	$(CXX) $(CXXFLAGS) $(LIB_CPPFLAGS) -g $(OPT_DEBUG) -c -o $@ $<
$(LIB_OBJ_DIR_DEBUG)/%_debug.o: $(SOURCE_DIR)/*/%.cpp
	$(CXX) $(CXXFLAGS) $(LIB_CPPFLAGS) -g $(OPT_DEBUG) -c -o $@ $<
$(LIB_OBJ_DIR_DEBUG)/%_debug.o: $(SOURCE_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) $(LIB_CPPFLAGS) -g $(OPT_DEBUG) -c -o $@ $<

# COMPILE RELEASE OBJECT FILES
$(LIB_OBJ_DIR)/%.o: $(SOURCE_DIR)/*/*/%.cpp
	$(CXX) $(CXXFLAGS) $(LIB_CPPFLAGS) $(OPT_RELEASE) -c -o $@ $<
$(LIB_OBJ_DIR)/%.o: $(SOURCE_DIR)/*/%.cpp
	$(CXX) $(CXXFLAGS) $(LIB_CPPFLAGS) $(OPT_RELEASE) -c -o $@ $<
$(LIB_OBJ_DIR)/%.o: $(SOURCE_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) $(LIB_CPPFLAGS) $(OPT_RELEASE) -c -o $@ $<

$(LIB_OBJ_TARGET): | $(LIB_OBJ_DIR)
$(LIB_OBJ_TARGET_DEBUG): | $(LIB_OBJ_DIR_DEBUG)

$(LIB_DIR):
	mkdir -p $(LIB_DIR)
$(LIB_OBJ_DIR):
	mkdir -p $(LIB_OBJ_DIR)
$(LIB_OBJ_DIR_DEBUG):
	mkdir -p $(LIB_OBJ_DIR_DEBUG)

-include $(LIB_OBJ_DIR)/*.d
-include $(LIB_OBJ_DIR_DEBUG)/*.d
