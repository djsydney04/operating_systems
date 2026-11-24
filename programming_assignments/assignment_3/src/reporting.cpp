#include "reporting.h"
#include "address_translation.h"
#include "simulator_config.h"

#include <ostream>

// Print the access to the memory
void print_access(std::ostream& output, const memory_access& access) {
    output << access.logical_address << " -> page " << access.page
           << ", offset " << access.byte_offset
           << ", physical address " << access.physical_address
           << ", value " << access.value
           << ", TLB " << (access.tlb_hit ? "hit" : "miss");
    if (access.page_fault) {
        output << ", page fault";
    }
    if (access.evicted_page != memory_layout::no_page) {
        output << ", replaced page " << access.evicted_page;
    }
    output << '\n';
}
// Print the statistics of the memory access
void print_statistics(std::ostream& output, std::size_t accesses,
                      std::size_t page_faults, std::size_t tlb_hits) {
    output << "Page fault rate: " << 100.0 * page_faults / accesses << "%\n"
           << "TLB hit rate: " << 100.0 * tlb_hits / accesses << "%\n";
}

// Write the header of the CSV file
void write_csv_header(std::ostream& output) {
    output << "logical_address,page_number,offset,tlb_status,page_fault,frame_number,"
              "physical_address,value,replaced_page,replaced_frame\n";
}

// Write the row of the CSV file
void write_csv_row(std::ostream& output, const memory_access& access) {
    // Determine the status of the TLB hit
    const char* tlb_status = access.tlb_hit ? "hit" : "miss";
    const char* page_fault = access.page_fault ? "yes" : "no";

    output << access.logical_address << ',' << access.page << ',' << access.byte_offset << ','
           << tlb_status << ',' << page_fault << ',' << access.frame << ','
           << access.physical_address << ',' << access.value << ',';
    if (access.evicted_page == memory_layout::no_page) {
        output << ',';
    } else {
        output << access.evicted_page << ',' << access.frame;
    }
    output << '\n';
}
