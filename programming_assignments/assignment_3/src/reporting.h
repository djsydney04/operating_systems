#pragma once

#include <cstddef>
#include <iosfwd>

struct memory_access;

void print_access(std::ostream& output, const memory_access& access);
void print_statistics(std::ostream& output, std::size_t accesses,
                      std::size_t page_faults, std::size_t tlb_hits);
void write_csv_header(std::ostream& output);
void write_csv_row(std::ostream& output, const memory_access& access);
