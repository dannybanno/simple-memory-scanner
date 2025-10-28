#ifndef SCANNER_H
#define SCANNER_H

#include "MemoryReader.h"
#include <vector>

template<typename T>
struct ScanResult {
    LPVOID address;
    T value;
    // TODO: Add constructor
};

template<typename T>
class Scanner {
private:
    MemoryReader* memReader;
    std::vector<ScanResult<T>> results;
    // TODO: Add members for storing results

public:
    Scanner(MemoryReader* reader) : memReader(reader) {}
    ~Scanner() = default;

    // TODO: Implement these functions
    std::vector<ScanResult<T>> scanForValue(T targetValue);
    std::vector<ScanResult<T>> scanForRange(T minValue, T maxValue);
    void filterChanged();
    void filterUnchanged();
    void showResults();
};

#endif