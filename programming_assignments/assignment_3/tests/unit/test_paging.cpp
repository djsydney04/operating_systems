#include "paging.h"

#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

namespace {
    int test_paging(ReplacementPolicy policy) {
        std::istringstream backing_store(
            std::string(memory_layout::page_size, '\xff') +
            std::string(memory_layout::page_size, 'B') +
            std::string(memory_layout::page_size, 'C'));
        Paging paging(backing_store, 2, policy);

        Paging::PageLoad loaded_page{};
        assert(paging.load_page(0, loaded_page));
        assert(loaded_page.frame == 0 && loaded_page.evicted_page == memory_layout::no_page);
        assert(paging.read_byte(0, 0) == -1);

        assert(paging.load_page(1, loaded_page));
        assert(loaded_page.frame == 1 && loaded_page.evicted_page == memory_layout::no_page);

        // Reuse page 0 just before loading a third page into full memory.
        paging.record_access(0);
        assert(paging.load_page(2, loaded_page));
        const int frame = loaded_page.frame;
        assert(frame == 0 || frame == 1);
        assert(loaded_page.evicted_page == frame);
        assert(paging.read_byte(frame, 0) == 'C');

        const int remaining_frame = 1 - frame;
        const int expected_byte = remaining_frame == 0 ? -1 : 'B';
        assert(paging.read_byte(remaining_frame, 0) == expected_byte);
        return loaded_page.evicted_page;
    }
}

int main() {
    const int fifo_victim = test_paging(ReplacementPolicy::fifo);
    assert(fifo_victim == 0);
    const int lru_victim = test_paging(ReplacementPolicy::lru);
    assert(lru_victim == 1);
    test_paging(ReplacementPolicy::random);
    std::cout << "PASS: paging and replacement\n";
}
