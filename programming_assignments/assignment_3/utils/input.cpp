#pragma once

#include "input.h"
#include <iostream>
#include <fstream>

std::vector<int> get_input(const std::string& filename, int& input) {

    std::vector<int> addresses;
    int address;    

    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
    }
    while (file >> address) {
        addresses.push_back(address);
    }
    file.close();

    return addresses;
}