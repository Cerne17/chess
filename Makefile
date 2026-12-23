# Thin wrapper over CMakePresets.json. Usage: make [target] [PRESET=debug|release|asan]
PRESET ?= debug
JOBS   ?= $(shell sysctl -n hw.ncpu 2>/dev/null || nproc)
BUILD  := build/$(PRESET)

.DEFAULT_GOAL := build
.PHONY: configure build run debug clean rebuild distclean help

$(BUILD)/CMakeCache.txt:
	cmake --preset $(PRESET)

configure: ## Re-run CMake configure
	cmake --preset $(PRESET)

build: $(BUILD)/CMakeCache.txt ## Compile (default)
	cmake --build --preset $(PRESET) --parallel $(JOBS)

run: build ## Compile and launch the game
	./$(BUILD)/chess

debug: build ## Compile and open in lldb
	lldb ./$(BUILD)/chess

clean: ## Remove the current preset build tree
	rm -rf $(BUILD)

rebuild: clean ## Clean, then compile
	$(MAKE) build PRESET=$(PRESET)

distclean: ## Remove all build trees and downloaded dependencies
	rm -rf build .cache compile_commands.json

help: ## List targets
	@grep -E '^[a-z]+:.*## ' $(MAKEFILE_LIST) | awk -F':.*## ' '{printf "  %-10s %s\n", $$1, $$2}'
	@echo "  PRESET=debug (default) | release | asan"
