#include "page_table.h"
#include "tlb.h"

#include <cassert>
#include <iostream>

namespace {
    void test_page_table() {
        PageTable table;
        assert(table.lookup(128) == -1);
        table.set_mapping(128, 0);
        assert(table.lookup(128) == 0);
        table.invalidate(128);
        assert(table.lookup(128) == -1);
    }

    void test_tlb() {
        Tlb tlb(ReplacementPolicy::lru);
        assert(tlb.lookup(128) == -1);
        tlb.insert(128, 0);
        assert(tlb.lookup(128) == 0);
        tlb.invalidate(128);
        assert(tlb.lookup(128) == -1);
    }
}

int main() {
    test_page_table();
    test_tlb();
    std::cout << "PASS: page table and TLB mappings\n";
}
