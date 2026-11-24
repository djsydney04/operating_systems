#include "core.h"
#include "address_translation.h"
#include "input_parsing.h"
#include "page_table.h"
#include "paging.h"
#include "reporting.h"
#include "tlb.h"

#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <system_error>

namespace {

    bool open_results_csv(const std::string& trace_filename, std::ofstream& csv) {
        // The output may already exist, even as another name for an input file.
        std::error_code path_error;
        if (std::filesystem::equivalent(csv_filename, trace_filename, path_error) ||
            std::filesystem::equivalent(csv_filename, backing_store_filename, path_error)) {
            std::cerr << "Error: " << csv_filename << " would overwrite an input file\n";
            return false;
        }

        csv.open(csv_filename);
        if (!csv.is_open()) {
            std::cerr << "Error: Could not open " << csv_filename << " for writing\n";
            return false;
        }
        write_csv_header(csv);
        return static_cast<bool>(csv);
    }

    //process the addresses from the trace file
    bool process_addresses(std::istream& trace, const std::string& trace_filename, const SimulatorOptions& options, std::ofstream& csv) {

        // open the backing store and paging
        std::ifstream backing_store;
        Paging paging(backing_store, options.frame_count, options.page_policy);
        // open the TLB
        Tlb tlb(options.tlb_policy);
        // open the page table
        PageTable page_table;
        // initialize the counters
        std::size_t tlb_hits = 0;
        std::size_t page_faults = 0;
        // initialize the access count
        std::size_t access_count = 0;

        // process the addresses from the trace file
        while (true) {
            // read the address from the trace file
            int raw_address;
            // read the address from the trace file
            const TraceRead read_status = read_trace_address(trace, raw_address);

            // check if the trace is at the end of the file
            if (read_status == TraceRead::end) {
                break;
            }
            // stops if the address is not a valid address 
            if (read_status == TraceRead::error) {
                std::cerr << "Error: Could not read address " << access_count + 1
                          << " in " << trace_filename << " (expected a decimal integer)\n";
                return false;
            }

            // Wait for the first valid address before opening the backing store and CSV.
            if (access_count == 0) {

                // open the backing store file 
                backing_store.open(backing_store_filename, std::ios::binary);

                if (!backing_store) {
                    std::cerr << "Error: Could not open " << backing_store_filename << '\n';
                    return false;
                }
                // open the csv file 
                if (!open_results_csv(trace_filename, csv)) {
                    return false;
                }
            }

            // creates a memory access object
            memory_access access{};
            // translates the address
            if (!translate_address(raw_address, tlb, page_table, paging, access)) {
                std::cerr << "Error: Could not translate address " << raw_address << '\n';
                return false;
            }
            // records tlb hits and page faults and increments the access count
            tlb_hits += access.tlb_hit;
            page_faults += access.page_fault;
            ++access_count;

            // prints the access to the console and writes the access to the csv file
            print_access(std::cout, access);
            write_csv_row(csv, access);
            if (!csv) {
                std::cerr << "Error: Could not write " << csv_filename << '\n';
                return false;
            }
        }
        // for an empty trace, just write the header to the csv since there are no traces to use. unlikely but might as well add guarding for this
        if (access_count == 0) {
            return open_results_csv(trace_filename, csv);
        }

        // prints the statistics to the console
        print_statistics(std::cout, access_count, page_faults, tlb_hits);

        return true;
    }
}

bool run_simulator(const std::string& trace_filename, const SimulatorOptions& options) {
    std::ifstream trace;

    if (!open_address_trace(trace_filename, trace)) {
        std::cerr << "Error: Could not open " << trace_filename << '\n';
        return false;
    }

    std::ofstream csv;

    // process the addresses from the trace file
    const bool success = process_addresses(trace, trace_filename, options, csv);

    if (!csv.is_open()) {
        return false;
    }

    csv.close();

    if (!csv) {
        std::cerr << "Error: Could not write " << csv_filename << '\n';
        return false;
    }

    return success;
}
