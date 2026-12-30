CXX = g++
CXXFLAGS = \
-std=c++20 \
-Wall \
-Wextra \
-Wpedantic \
-Wshadow \
-Wconversion \
-Wsign-conversion \
-Wredundant-move \
-Wpessimizing-move \
-g \
-O0 \
-fsanitize=address,undefined \
-fno-omit-frame-pointer \
-fmax-errors=1

# List of module directories
DEFAULT_MODULE_DIRS := . \
logging \
file_reading \
reading \
neon_compiler \
neon_compiler/lexer \
neon_compiler/parser \
neon_compiler/analysis/impl \
neon_compiler/ast \
neon_compiler/ast/impl \
neon_compiler/semantic_analyser

TEST_MODULE_DIRS := \
tests/neon_compiler/lexer \
tests/neon_compiler/parser \
tests/neon_compiler/token_reader

IS_TEST := $(if $(filter-out test,$(MAKECMDGOALS)),true,false)

# Change if tests are being run
ifeq ($(IS_TEST),true)
MODULE_DIRS := $(filter-out test,$(MAKECMDGOALS))
else
MODULE_DIRS := $(DEFAULT_MODULE_DIRS)
endif

# Collect all source files from the _module.txt files
SOURCES := $(foreach dir, $(MODULE_DIRS), $(addprefix $(dir)/, $(shell cat $(dir)/_module.txt)))

# Append ".cpp" to each source file name
SOURCES_CPP := $(addsuffix .cpp, $(SOURCES))

# Define the output executable name
ifeq ($(IS_TEST),true)
TARGET = test_runner
else
TARGET = build
endif

# Default target
all: $(TARGET)

.PHONY: test
test:
	@status=0; \
	for suite in $(TEST_MODULE_DIRS); do \
		$(MAKE) $$suite || status=1; \
	done; \
	exit $$status

$(MODULE_DIRS): $(TARGET)

# Rule to create the executable directly from source files
$(TARGET): $(SOURCES_CPP)
	$(CXX) $(CXXFLAGS) -o $@ $^
	@if [ "$(IS_TEST)" = "true" ]; then \
		echo "Building and running test: $@"; \
		echo "Using modules: $(MODULE_DIRS)"; \
		./$(TARGET); status=$$?; \
		rm -f $(TARGET); \
		exit $$status; \
	fi

# Clean rule to remove the target
clean:
	rm -f $(TARGET)
