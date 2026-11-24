#pragma once

#include "simulator_config.h"

#include <cstdint>
#include <random>
#include <vector>

class Replacement {
public:
    Replacement(ReplacementPolicy policy, int slot_count);

    void record_load(int slot);
    void record_access(int slot);
    int select_victim();

private:
    ReplacementPolicy policy_;
    std::vector<std::uint64_t> timestamps_;
    std::uint64_t clock_ = 0;
    std::mt19937 random_{};
};
