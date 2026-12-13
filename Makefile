CXX ?= g++
CFORMAT_INCLUDE ?= ../openCF/include
CPPFLAGS += -Iinclude -I. -I$(CFORMAT_INCLUDE)
CXXFLAGS ?= -std=c++20 -Wall -Wextra -pedantic
LDFLAGS ?=
LDLIBS ?=

BUILD_DIR ?= build
CPPCHECK ?= cppcheck
DOXYGEN ?= doxygen

ifeq ($(OS),Windows_NT)
MKDIR_P = if not exist "$@" mkdir "$@"
REMOVE_BUILD_DIR = if exist "$(BUILD_DIR)" rmdir /S /Q "$(BUILD_DIR)"
else
MKDIR_P = mkdir -p "$@"
REMOVE_BUILD_DIR = rm -rf "$(BUILD_DIR)"
endif

TEST_SOURCES := $(wildcard test/*.cpp)
EXAMPLE_SOURCES := $(wildcard example/*.cpp)
TEST_BINS := $(patsubst test/%.cpp,$(BUILD_DIR)/tests/%,$(TEST_SOURCES))
EXAMPLE_BINS := $(patsubst example/%.cpp,$(BUILD_DIR)/examples/%,$(EXAMPLE_SOURCES))

.PHONY: all tests test examples run-examples static-check docs clean help

all: tests

tests: $(TEST_BINS)

test: tests
	@$(foreach binary,$(TEST_BINS),$(binary) && ) echo "All tests passed"

examples: $(EXAMPLE_BINS)

run-examples: examples
	@$(foreach binary,$(EXAMPLE_BINS),$(binary) && ) echo "All examples finished"

$(BUILD_DIR)/tests/%: test/%.cpp | $(BUILD_DIR)/tests
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

$(BUILD_DIR)/examples/%: example/%.cpp | $(BUILD_DIR)/examples
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

$(BUILD_DIR)/tests $(BUILD_DIR)/examples:
	$(MKDIR_P)

static-check:
	$(CPPCHECK) --std=c++20 --enable=warning,style,performance,portability \
		--error-exitcode=1 -I include include/etl.hpp include/etl test example

docs:
	$(DOXYGEN) Doxyfile

clean:
	$(REMOVE_BUILD_DIR)

help:
	@echo "Available targets:"
	@echo "  all           Build all test programs (default)"
	@echo "  tests         Build all test programs"
	@echo "  test          Build and run all test programs"
	@echo "  examples      Build all example programs"
	@echo "  run-examples  Build and run all example programs"
	@echo "  static-check  Run cppcheck on headers, tests, and examples"
	@echo "  docs          Generate the Doxygen documentation"
	@echo "  clean         Remove generated build files"
