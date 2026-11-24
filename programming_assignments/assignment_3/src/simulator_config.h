#pragma once

namespace memory_layout {

    // virtual address bits and offset bits
    inline constexpr int virtual_address_bits = 16;
    inline constexpr int offset_bits = 8;
    inline constexpr int page_size = 1 << offset_bits;
    inline constexpr int page_count = 1 << (virtual_address_bits - offset_bits);
    inline constexpr unsigned int virtual_address_mask = (1u << virtual_address_bits) - 1;
    inline constexpr int offset_mask = page_size - 1;

    // default and limited frame counts
    inline constexpr int default_frame_count = page_count;
    inline constexpr int limited_frame_count = 128;
    inline constexpr int no_page = -1;
    inline constexpr int no_frame = -1;
}

//backing store path/filename 
inline constexpr char backing_store_filename[] = "BACKING_STORE.bin";
inline constexpr char csv_filename[] = "results.csv";

//replacement policies
enum class ReplacementPolicy { fifo, lru, random };

// Sets defaults for testing and for general use. These can be changes via the args by passing in the -tlb and -page flags but just setting defualts so I can manually test a bit more easily. 
struct SimulatorOptions {
    ReplacementPolicy tlb_policy = ReplacementPolicy::lru;
    ReplacementPolicy page_policy = ReplacementPolicy::fifo;
    int frame_count = memory_layout::default_frame_count;
};
