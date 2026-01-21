# Compiler and flags
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -O2 -Iinclude
CFLAGS_DEBUG = -std=c11 -Wall -Wextra -g -fsanitize=address,undefined -Iinclude

# Directories
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
BIN_DIR = bin
DATA_DIR = data

# Target executable
TARGET = $(BIN_DIR)/ev_demo

# Source files (organized by module)
CORE_SRC = $(SRC_DIR)/core/slist.c $(SRC_DIR)/core/queue.c \
           $(SRC_DIR)/core/stack.c $(SRC_DIR)/core/heap.c

STATION_SRC = $(SRC_DIR)/station/station_index.c \
              $(SRC_DIR)/station/advanced_queries.c

GEOGRAPHY_SRC = $(SRC_DIR)/geography/nary.c

EVENTS_SRC = $(SRC_DIR)/events/events.c \
             $(SRC_DIR)/events/mru_manager.c

RULES_SRC = $(SRC_DIR)/rules/rules.c

LOADERS_SRC = $(SRC_DIR)/loaders/csv_loader.c \
              $(SRC_DIR)/loaders/json_loader.c

MAIN_SRC = $(SRC_DIR)/main.c

ALL_SRC = $(CORE_SRC) $(STATION_SRC) $(GEOGRAPHY_SRC) \
          $(EVENTS_SRC) $(RULES_SRC) $(LOADERS_SRC) $(MAIN_SRC)

# Object files (in build directory, mirroring source structure)
CORE_OBJ = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(CORE_SRC))
STATION_OBJ = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(STATION_SRC))
GEOGRAPHY_OBJ = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(GEOGRAPHY_SRC))
EVENTS_OBJ = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(EVENTS_SRC))
RULES_OBJ = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(RULES_SRC))
LOADERS_OBJ = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(LOADERS_SRC))
MAIN_OBJ = $(BUILD_DIR)/main.o

ALL_OBJ = $(CORE_OBJ) $(STATION_OBJ) $(GEOGRAPHY_OBJ) \
          $(EVENTS_OBJ) $(RULES_OBJ) $(LOADERS_OBJ) $(MAIN_OBJ)

# Default target
.PHONY: all
all: $(TARGET)

# Link executable
$(TARGET): $(ALL_OBJ) | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $(ALL_OBJ)
	@echo ""
	@echo "Build successful: $@"
	@echo ""

# Compile source files to object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Create necessary directories
$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)/core $(BUILD_DIR)/station $(BUILD_DIR)/geography \
	         $(BUILD_DIR)/events $(BUILD_DIR)/rules $(BUILD_DIR)/loaders

# Debug build with sanitizers
.PHONY: debug
debug: CFLAGS = $(CFLAGS_DEBUG)
debug: clean $(TARGET)
	@echo "Debug build complete with AddressSanitizer"

# Run the demo
.PHONY: run
run: $(TARGET)
	@echo "Running ChargeCraft demo..."
	@echo ""
	@cd $(BIN_DIR) && ln -sf ../data/izivia_tp_subset.csv . && ln -sf ../data/izivia_tp_min.json . && ./ev_demo

# Clean build artifacts
.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)
	rm -rf $(BIN_DIR)
	rm -f output/*.csv
	@echo "Clean complete"

# Clean everything including output
.PHONY: distclean
distclean: clean
	rm -rf output/*
	@echo "Distribution clean complete"

# Show project structure
.PHONY: tree
tree:
	@echo "📁 Project Structure:"
	@echo ""
	@find . -type d \( -path ./.claude -o -path ./build -o -path ./.git \) -prune -o -type d -print | \
		grep -v "^\./\." | sort | sed 's|^\./||' | sed 's|[^/]*/|  |g' | sed 's|  \([^/]*\)|├── \1|'

# Help
.PHONY: help
help:
	@echo "ChargeCraft Build System"
	@echo "========================"
	@echo ""
	@echo "Targets:"
	@echo "  make              - Build the project (default)"
	@echo "  make debug        - Build with debug symbols and sanitizers"
	@echo "  make run          - Build and run the demo"
	@echo "  make clean        - Remove build artifacts"
	@echo "  make distclean    - Remove build artifacts and outputs"
	@echo "  make tree         - Show project structure"
	@echo "  make help         - Show this help message"
	@echo ""
	@echo "Directories:"
	@echo "  src/              - Source files (.c)"
	@echo "  include/          - Header files (.h)"
	@echo "  build/            - Object files (.o)"
	@echo "  bin/              - Executables"
	@echo "  data/             - Input datasets"
	@echo "  output/           - Generated results"
	@echo "  docs/             - Documentation"
	@echo ""

# Dependency tracking (automatic)
-include $(ALL_OBJ:.o=.d)

$(BUILD_DIR)/%.d: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -MM -MT $(BUILD_DIR)/$*.o $< > $@

.PHONY: all debug run clean distclean tree help
