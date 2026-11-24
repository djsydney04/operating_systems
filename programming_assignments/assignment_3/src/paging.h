#pragma once

#include "replacement.h"

#include <array>
#include <iosfwd>
#include <vector>

class Paging {
public:
    struct PageLoad {
        int frame;
        int evicted_page;
    };

    Paging(std::istream& backing_store, int frame_count, ReplacementPolicy policy);

    bool load_page(int page, PageLoad& loaded_page);

    void record_access(int frame);

    int read_byte(int frame, int byte_offset) const;

private:
    struct Frame {
        int page = memory_layout::no_page;
        std::array<char, memory_layout::page_size> bytes{};
    };

    std::istream& backing_store_;
    std::vector<Frame> frames_;
    int next_free_frame_ = 0;

    Replacement replacement_;
};
