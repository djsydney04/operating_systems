#include "paging.h"

#include <istream>

// Constructor for the Paging class
Paging::Paging(std::istream& backing_store, int frame_count, ReplacementPolicy policy)
    : backing_store_(backing_store), frames_(frame_count),
      replacement_(policy, frame_count) {}

// Load a page from the backing store
bool Paging::load_page(int page, PageLoad& loaded_page) {
    // Define a new frame
    Frame incoming;
    // Define the page number
    incoming.page = page;
    // Calculate the offset in the backing store
    const int backing_offset = page * memory_layout::page_size;

    // Seek to the offset in the backing store
    backing_store_.seekg(backing_offset, std::ios::beg);

    // Read the page from the backing store
    if (!backing_store_.read(incoming.bytes.data(), incoming.bytes.size())) {
        return false;
    }

    // Select a frame
    int frame;
    // If there is a free frame, use it else, make the replacment
    if (next_free_frame_ < static_cast<int>(frames_.size())) {
        frame = next_free_frame_;
        ++next_free_frame_;
    } else {
        frame = replacement_.select_victim();
    }

    // Set the frame number
    loaded_page.frame = frame;
    // Set the evicted page number
    loaded_page.evicted_page = frames_[frame].page;
    // Set the frame
    frames_[frame] = incoming;
    // Record the load
    replacement_.record_load(frame);
    return true;
}

// Record the access to a frame
void Paging::record_access(int frame) {
    replacement_.record_access(frame);
}

// Read a byte from a frame
int Paging::read_byte(int frame, int byte_offset) const {
    // Define the signed byte boundary and the byte value count
    constexpr int signed_byte_boundary = 128;
    constexpr int byte_value_count = 256;

    // Calculate the value of the byte
    const int value = static_cast<unsigned char>(frames_[frame].bytes[byte_offset]);
    if (value >= signed_byte_boundary) {
        return value - byte_value_count;
    }
    return value;
}
