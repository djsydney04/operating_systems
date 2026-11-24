#pragma once

#include "replacement.h"

#include <array>

class Tlb {
public:
    explicit Tlb(ReplacementPolicy policy);
    int lookup(int page);
    void insert(int page, int frame);
    void invalidate(int page);

private:
    static constexpr int capacity = 16;

    struct Entry {
        int page = memory_layout::no_page;
        int frame = memory_layout::no_frame;
    };

    std::array<Entry, capacity> entries_{};
    Replacement replacement_;
};
