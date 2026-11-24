#include "input_parsing.h"
#include "simulator_config.h"

#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

int main() {
    constexpr char trace_file[] = "tests/fixtures/addresses.txt";
    SimulatorOptions options;
    std::string error;
    const char* args[] = {"vmmgr", trace_file, "-frames", "128",
                          "-tlb", "random", "-page", "lru"};
    assert(parse_options(8, args, options, error));
    assert(options.frame_count == memory_layout::limited_frame_count);
    assert(options.tlb_policy == ReplacementPolicy::random);
    assert(options.page_policy == ReplacementPolicy::lru);

    const char* bad_args[] = {"vmmgr", trace_file, "-tlb", "fifo"};
    assert(!parse_options(4, bad_args, options, error));
    assert(error == "Unsupported policy for -tlb: fifo");

    std::ifstream trace;
    assert(open_address_trace(trace_file, trace));
    int address;
    assert(read_trace_address(trace, address) == TraceRead::address);
    assert(address == 16916);

    std::istringstream valid("+7");
    assert(read_trace_address(valid, address) == TraceRead::address && address == 7);
    assert(read_trace_address(valid, address) == TraceRead::end);

    std::istringstream malformed("12x");
    assert(read_trace_address(malformed, address) == TraceRead::error);

    std::istringstream overflow("99999999999999999999");
    assert(read_trace_address(overflow, address) == TraceRead::error);

    std::cout << "PASS: command-line options and address trace input\n";
}
