#pragma once

class PageTable;
class Paging;
class Tlb;

struct memory_access {
    int logical_address;
    int page;
    int byte_offset;
    int frame;
    int physical_address;
    int value;
    bool tlb_hit;
    bool page_fault;
    int evicted_page;  // -1 when no page was replaced.
};

bool translate_address(int raw_address, Tlb& tlb, PageTable& page_table,
                       Paging& paging, memory_access& access);
