#include "address_translation.h"
#include "reporting.h"

#include <cassert>
#include <iostream>
#include <sstream>

int main() {
    std::ostringstream csv;
    write_csv_header(csv);
    write_csv_row(csv, memory_access{32769, 128, 1, 2, 513, -3, true, false, -1});
    write_csv_row(csv, memory_access{32768, 128, 0, 0, 0, 42, false, true, 0});
    assert(csv.str() ==
           "logical_address,page_number,offset,tlb_status,page_fault,frame_number,"
           "physical_address,value,replaced_page,replaced_frame\n"
           "32769,128,1,hit,no,2,513,-3,,\n"
           "32768,128,0,miss,yes,0,0,42,0,0\n");
    std::cout << "PASS: CSV reporting\n";
}
