#pragma once
#include <string>

struct Record {
    long long phone;       // key (unique phone number)
    std::string name;
    std::string city;
    std::string package;
    double balance;
};