#pragma once
// Process memory in MB.
//   currentMemoryMB() = memory in use right now
//   peakMemoryMB()    = highest memory the process has used so far
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <psapi.h>
inline double currentMemoryMB() {
    PROCESS_MEMORY_COUNTERS pmc;
    GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc));
    return pmc.WorkingSetSize / (1024.0 * 1024.0);
}
inline double peakMemoryMB() {
    PROCESS_MEMORY_COUNTERS pmc;
    GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc));
    return pmc.PeakWorkingSetSize / (1024.0 * 1024.0);
}
#else
#include <fstream>
#include <string>
#include <cstdlib>
// Linux fallback (used only for testing): reads VmRSS / VmHWM from /proc
inline double readStatusMB(const std::string& key) {
    std::ifstream f("/proc/self/status");
    std::string line;
    while (std::getline(f, line))
        if (line.compare(0, key.size(), key) == 0)
            return std::atof(line.c_str() + key.size()) / 1024.0;   // value is in kB
    return 0.0;
}
inline double currentMemoryMB() { return readStatusMB("VmRSS:"); }
inline double peakMemoryMB()    { return readStatusMB("VmHWM:"); }
#endif