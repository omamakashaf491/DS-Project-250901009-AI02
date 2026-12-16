#pragma once
#include "record.h"
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>

// Reads a CSV file with the header: phone,name,city,package,balance
// std::vector is used here only for file loading (auxiliary I/O);
// the data structures under test never use it.
// maxRecords = 0 means "read everything".
inline std::vector<Record> loadRecords(const std::string& path, size_t maxRecords = 0) {
    std::vector<Record> out;
    std::ifstream file(path.c_str());
    if (!file.is_open()) return out;           // caller checks for an empty result

    std::string line;
    std::getline(file, line);                  // skip the header row
    while (std::getline(file, line)) {
        if (maxRecords != 0 && out.size() >= maxRecords) break;
        if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);  // Windows line ending

        std::stringstream ss(line);
        std::string phone, name, city, pkg, balance;
        if (!std::getline(ss, phone, ',')) continue;
        std::getline(ss, name, ',');
        std::getline(ss, city, ',');
        std::getline(ss, pkg, ',');
        std::getline(ss, balance, ',');

        Record r;
        r.phone = std::atoll(phone.c_str());
        r.name = name;
        r.city = city;
        r.package = pkg;
        r.balance = std::atof(balance.c_str());
        out.push_back(r);
    }
    return out;
}