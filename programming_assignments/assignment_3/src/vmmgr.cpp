#include "core.h"
#include "input_parsing.h"

#include <iostream>
#include <string>

int main(int argc, char* argv[]) {

    // parse the options and create error string
    SimulatorOptions options;
    std::string error;
    // if the options are not parsed correctly, print the error and the usage instructions
    if (argc > 1 && !parse_options(argc, argv, options, error)) {
        std::cerr << "Error: " << error << '\n'
                  << "Usage: " << argv[0] << " (runs the sample trace)\n"
                  << "       " << argv[0]
                  << " <trace-file> [-tlb lru|random] [-page fifo|lru|random] [-frames "
                  << memory_layout::limited_frame_count << '|'
                  << memory_layout::default_frame_count << "]\n";
        return 1;
    }

    // run the simulator
    const char* trace_file = argc > 1 ? argv[1] : "tests/fixtures/addresses.txt";
    const bool success = run_simulator(trace_file, options);
    if (!success) {
        std::cerr << "Error: Failed to run the simulator\n";
        return 1;
    }
    return 0;
}

