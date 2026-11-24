#include "tlb.h"

Tlb::Tlb(ReplacementPolicy policy) : replacement_(policy, capacity) {}

// Lookup a page in the TLB
int Tlb::lookup(int page) {
    // Iterate through the entries and return the frame if the page is found
    for (int slot = 0; slot < capacity; ++slot) {
        if (entries_[slot].page == page) {
            // Record the access to the page
            replacement_.record_access(slot);
            return entries_[slot].frame;
        }
    }
    // If no page is found, return no frame
    return memory_layout::no_frame;
}

// Insert a new page into the TLB
void Tlb::insert(int page, int frame) {
    int slot = 0;
    // Find an empty slot 
    while (slot < capacity && entries_[slot].page != memory_layout::no_page) {
        ++slot;
    }
    // If no empty slot is found, select a victim using the replacement policy
    if (slot == capacity) {
        slot = replacement_.select_victim();
    }
    // Insert the new page into the TLB
    entries_[slot] = Entry{page, frame};
    // Record the access to the new page
    replacement_.record_load(slot);
}

// Invalidate a page in the TLB
void Tlb::invalidate(int page) {
    // Iterate through the entries and invalidate the page if it is found
    for (Entry& entry : entries_) {
        if (entry.page == page) {
            entry = Entry{};
            return;
        }
    }
}
