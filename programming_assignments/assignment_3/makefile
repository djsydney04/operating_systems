# Makefile
# Project is split across multiple files so this Makefile is used to build and test the project

# Compiler and flags
CXX = g++
CXXFLAGS += -std=c++17 -Wall -Wextra -pedantic
CPPFLAGS += -Isrc -Iutils

# Executables
VMMGR = vmmgr
TEST_INPUT = test_input
TEST_MAPPINGS = test_mappings
TEST_PAGING = test_paging
TEST_REPORTING = test_reporting
TEST_BINARIES = $(TEST_INPUT) $(TEST_MAPPINGS) $(TEST_PAGING) $(TEST_REPORTING)
MEMORY_SOURCES = src/paging.cpp src/tlb.cpp src/replacement.cpp
REPORTING_SOURCE = src/reporting.cpp
SOURCES = src/vmmgr.cpp src/core.cpp src/address_translation.cpp $(MEMORY_SOURCES) $(REPORTING_SOURCE) utils/input_parsing.cpp
HEADERS = $(wildcard src/*.h utils/*.h)

.PHONY: all run test clean

# Targets
all: $(VMMGR)

# Build the virtual memory manager
$(VMMGR): $(SOURCES) $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(LDFLAGS) $(SOURCES) $(LDLIBS) -o $@

# Run the virtual memory manager
run: $(VMMGR)
	./$(VMMGR)

# Build the unit tests
$(TEST_INPUT): tests/unit/test_input.cpp utils/input_parsing.cpp utils/input_parsing.h src/simulator_config.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -UNDEBUG $(LDFLAGS) $(filter %.cpp,$^) $(LDLIBS) -o $@

# Build the unit tests
$(TEST_MAPPINGS): tests/unit/test_mappings.cpp src/tlb.cpp src/replacement.cpp src/page_table.h src/tlb.h src/replacement.h src/simulator_config.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -UNDEBUG $(LDFLAGS) $(filter %.cpp,$^) $(LDLIBS) -o $@

# Build the unit tests
$(TEST_PAGING): tests/unit/test_paging.cpp src/paging.cpp src/replacement.cpp src/paging.h src/replacement.h src/simulator_config.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -UNDEBUG $(LDFLAGS) $(filter %.cpp,$^) $(LDLIBS) -o $@

# Build the unit tests
$(TEST_REPORTING): tests/unit/test_reporting.cpp $(REPORTING_SOURCE) src/reporting.h src/address_translation.h src/simulator_config.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -UNDEBUG $(LDFLAGS) $(filter %.cpp,$^) $(LDLIBS) -o $@

# Run the unit tests
test: $(TEST_BINARIES)
	./$(TEST_INPUT)
	./$(TEST_MAPPINGS)
	./$(TEST_PAGING)
	./$(TEST_REPORTING)

# Clean the project
clean:
	rm -f $(VMMGR) $(TEST_BINARIES) results.csv
