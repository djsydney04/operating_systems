#pragma once

#include "simulator_config.h"

#include <string>

bool run_simulator(const std::string& trace_filename, const SimulatorOptions& options = {});
