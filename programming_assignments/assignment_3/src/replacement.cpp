#include "replacement.h"

// Constructor for the Replacement class
Replacement::Replacement(ReplacementPolicy policy, int slot_count)
    : policy_(policy), timestamps_(slot_count) {}

// Record the load of a page
void Replacement::record_load(int slot) {
    timestamps_[slot] = ++clock_;
}

// Record the access of a page
void Replacement::record_access(int slot) {
    if (policy_ == ReplacementPolicy::lru) {
        timestamps_[slot] = ++clock_;
    }
}

// Select a victim using the replacement policy
int Replacement::select_victim() {
    const int slot_count = static_cast<int>(timestamps_.size());
    if (policy_ == ReplacementPolicy::random) {
        std::uniform_int_distribution<int> index(0, slot_count - 1);
        return index(random_);
    }

    // FIFO and LRU both replace the slot with the oldest timestamp.
    int victim = 0;
    for (int slot = 1; slot < slot_count; ++slot) {
        if (timestamps_[slot] < timestamps_[victim]) {
            victim = slot;
        }
    }
    return victim;
}
