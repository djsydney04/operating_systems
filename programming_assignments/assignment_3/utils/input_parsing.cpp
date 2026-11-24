#include "input_parsing.h"
#include "simulator_config.h"

#include <cstddef>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {

    //parse the replacement policy 
    bool parse_policy(const std::string& name, ReplacementPolicy& policy) {
        if (name == "fifo") {
            policy = ReplacementPolicy::fifo;
        } else if (name == "lru") {
            policy = ReplacementPolicy::lru;
        } else if (name == "random") {
            policy = ReplacementPolicy::random;
        } else {
            return false;
        }
        return true;
    }
}

//parse the options 
bool parse_options(int argc, const char* const argv[], SimulatorOptions& options,std::string& error) {

    // check the input arguments 
    if (argc < 2) {
        error = "Missing trace filename";
        return false;
    }
    if (argc % 2 != 0) {
        error = std::string("Missing value for ") + argv[argc - 1];
        return false;
    }

    // iterate through the arguments and parse the options
    for (int i = 2; i < argc; i += 2) {
        const std::string flag = argv[i];
        const std::string value = argv[i + 1];

        // parse the frame count
        if (flag == "-frames") {
            if (value == std::to_string(memory_layout::limited_frame_count)) {
                options.frame_count = memory_layout::limited_frame_count;
            } else if (value == std::to_string(memory_layout::default_frame_count)) {
                options.frame_count = memory_layout::default_frame_count;
            } else {
                error = "Unsupported frame count. Options are " + std::to_string(memory_layout::limited_frame_count) + " or " + std::to_string(memory_layout::default_frame_count) + ". You entered " + value;
                return false;
            }
            continue;
        }

        // reject unknown flags before parsing the policy
        if (flag != "-tlb" && flag != "-page") {
            error = "Unknown option: " + flag;
            return false;
        }

        // initialize the replacement policy
        ReplacementPolicy policy;
        
        // The handout requires fifo for physical page replacement. I kept the TLB policy options to lru and random, so this check rejects fifo for -tlb.
        if (!parse_policy(value, policy) ||
            (flag == "-tlb" && policy == ReplacementPolicy::fifo)) {
            error = "Unsupported policy for " + flag + ": " + value;
            return false;
        }
        // set the replacement policy
        if (flag == "-tlb") {
            options.tlb_policy = policy;
        } else { // set the physical page replacement policy
            options.page_policy = policy;
        }
    }
    return true;
}

//open the address trace file and checks for errors with opening the file 
bool open_address_trace(const std::string& filename, std::ifstream& trace) {
    // open the file
    trace.open(filename);
    if (!trace) {
        std::cerr << "Error: Could not open file " << filename << '\n';
        return false;
    }
    return true;
}
//reads the address from the trace file 
TraceRead read_trace_address(std::istream& trace, int& address) {
    std::string token;

    // check if the trace is at the end of the file 
    if (!(trace >> token)) {
        if (trace.eof() && !trace.bad()) {
            return TraceRead::end;
        }
        return TraceRead::error;
    }

    try {
        // convert the token to an address
        std::size_t characters_read = 0;
        const int parsed_address = std::stoi(token, &characters_read);
        // Reject tokens like "256x" where only part of the text is a number.
        if (characters_read != token.size()) {
            return TraceRead::error;
        }
        // set the address
        address = parsed_address;
        return TraceRead::address;
    } catch (const std::logic_error&) {
        // return an error if the token is not a valid address
        return TraceRead::error;
    }
}
