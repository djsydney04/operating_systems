#pragma once

#include <iosfwd>
#include <string>

struct SimulatorOptions;

enum class TraceRead { address, end, error };

bool parse_options(int argc, const char* const argv[], SimulatorOptions& options,std::string& error);

bool open_address_trace(const std::string& filename, std::ifstream& trace);

TraceRead read_trace_address(std::istream& trace, int& address);

