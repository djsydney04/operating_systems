#include "address_translation.h"
#include "page_table.h"
#include "paging.h"
#include "simulator_config.h"
#include "tlb.h"

#include <cstdint>
#include <iostream>

namespace {
    // both offset_bits and offset_masks are set in the config file
    // page number helper (shifts the address to the right by the offset bits)
    int page_number(int address) {
        return address >> memory_layout::offset_bits;
    }

    // offset helper (masks the address to the offset bits)
    int offset(int address) {
        return address & memory_layout::offset_mask;
    }

    bool handle_page_fault(int page, Tlb& tlb, PageTable& page_table, Paging& paging, Paging::PageLoad& loaded_page) {

        //makes sure that we only updat the page table and TLB if the page is successfully loaded
        if (!paging.load_page(page, loaded_page)) {
            std::cerr << "Error: Could not load page " << page
                      << " from " << backing_store_filename << '\n';
            return false;
        }

        // remove the evicted pages mapping from the page table and TLB
        if (loaded_page.evicted_page != memory_layout::no_page) {
            page_table.invalidate(loaded_page.evicted_page);
            tlb.invalidate(loaded_page.evicted_page);
        }

        // Record where the newly loaded page lives.
        page_table.set_mapping(page, loaded_page.frame);
        return true;
    }
}

bool translate_address(int raw_address, Tlb& tlb, PageTable& page_table, Paging& paging, memory_access& access) {

    // Keep the low 16 bits because the simulator uses 16-bit virtual addresses.
    const std::uint32_t address =static_cast<std::uint32_t>(raw_address) & memory_layout::virtual_address_mask;

    // get the page number and byte offset & lookup the frame in the TLB
    const int page = page_number(address);
    const int byte_offset = offset(address);
    int frame = tlb.lookup(page);
    
    // check if the frame is valid
    const bool tlb_hit = frame != memory_layout::no_frame;
    // initialize page fault and evicted page
    bool page_fault = false;
    int evicted_page = memory_layout::no_page;

    // if there is a TLB miss, look up the frame in the page table
    if (!tlb_hit) {
        // look up the frame in the page table
        frame = page_table.lookup(page);
        // otherwise, handle the page fault if no frame is found in the page table
        if (frame == memory_layout::no_frame) {
            Paging::PageLoad loaded_page{};
            if (!handle_page_fault(page, tlb, page_table, paging, loaded_page)) {
                return false;
            }
            // record the frame and evicted page
            frame = loaded_page.frame;
            // record the evicted page
            evicted_page = loaded_page.evicted_page;
            page_fault = true;
        }
        // insert the frame into the TLB
        tlb.insert(page, frame);
    }

    // record the access if there is no page fault
    if (!page_fault) {
        paging.record_access(frame);
    }

    // record the access details that get uses in core.cpp for console and csv output
    access.logical_address = raw_address;
    access.page = page;
    access.byte_offset = byte_offset;
    access.frame = frame;
    access.physical_address = frame * memory_layout::page_size + byte_offset;
    access.value = paging.read_byte(frame, byte_offset);
    access.tlb_hit = tlb_hit;
    access.page_fault = page_fault;
    access.evicted_page = evicted_page;
    return true;
}
