#pragma once

#include "simulator_config.h"

#include <array>

class PageTable {
public:
    PageTable() {
        frames_.fill(memory_layout::no_frame);
    }

    int lookup(int page) const {
        return frames_[page];
    }

    void set_mapping(int page, int frame) {
        frames_[page] = frame;
    }

    void invalidate(int page) {
        frames_[page] = memory_layout::no_frame;
    }

private:
    std::array<int, memory_layout::page_count> frames_;
};
