
HEADERS := $(sort $(shell find $(SOURCE_DIR) -name '*.hpp'))

# Strip $(SOURCE_DIR)/ from the start of the path before prefixing with $(INCLUDE_DIR)/.
# To perform a simple substitution would be incorrect e.g.
# If SOURCE_DIR := source and INCLUDE_DIR := LST/include,
# source/resource/Name.hpp
# would become
# include/LST/reinclude/LST/Name.hpp
COPIED_HEADERS := $(addprefix $(INCLUDE_DIR)/, $(HEADERS:$(SOURCE_DIR)/%=%))

########################################################

.PHONY: copy-headers
copy-headers: $(COPIED_HEADERS)

.PHONY: debug-copy-headers
debug-copy-headers:
	@echo
	@echo HEADERS:
	@echo $(HEADERS)
	@echo
	@echo COPIED_HEADERS:
	@echo $(COPIED_HEADERS)
	@echo

.PHONY: clean-headers
clean-headers:
	rm -rf $(INCLUDE_DIR)

########################################################

$(INCLUDE_DIR)/%: $(SOURCE_DIR)/%
	mkdir -p $(dir $@) && cp -af $< $@

