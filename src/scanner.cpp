#include "../include/Scanner.h"
#include "../include/ProcessManager.h"
#include <iostream>
#include <algorithm>

template<typename T>
std::vector<ScanResult<T>> Scanner<T>::scanForValue(T targetValue) {

    memReader->scanMemoryRegions();
    auto memRegions = memReader->getMemoryRegions();

    for (auto& m : memRegions) {
        if (!(m.Protect & (PAGE_READONLY | PAGE_READWRITE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE)))
            continue;

        std::vector<char> buffer(m.RegionSize);

        if (!memReader->readMemory(m.BaseAddress, buffer.data(), buffer.size())) {
            std::cout << "[-] Failed reading region at: " << m.BaseAddress << std::endl;
            continue;
        }

        for (size_t i = 0; i + sizeof(T) <= buffer.size(); i++) {
            T* p = reinterpret_cast<T*>(&buffer[i]);
            if (*p == targetValue) {
                ScanResult<T> result;
                result.address = reinterpret_cast<LPVOID>(
                    reinterpret_cast<uintptr_t>(m.BaseAddress) + i
                    );
                result.value = *p;
                results.push_back(result);

                std::cout << "[+] Found value " << *p << " at " << result.address << std::endl;
            }
        }
    }

    return results;
}


template<typename T>
std::vector<ScanResult<T>> Scanner<T>::scanForRange(T minValue, T maxValue) {
    memReader->scanMemoryRegions();
    auto memRegions = memReader->getMemoryRegions();

    for (auto& m : memRegions) {
        if (!(m.Protect & (PAGE_READONLY | PAGE_READWRITE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE)))
            continue;

        std::vector<char> buffer(m.RegionSize);

        if (!memReader->readMemory(m.BaseAddress, buffer.data(), buffer.size())) {
            std::cout << "[-] - Failed reading region at: " << m.BaseAddress << std::endl;
            continue;
        }

        for (size_t i = 0; i + sizeof(T) <= buffer.size(); i++) {
            T* p = reinterpret_cast<T*>(&buffer[i]);
            if (*p >= minValue && *p <= maxValue) {
                ScanResult<T> result;
                result.address = reinterpret_cast<LPVOID>(
                    reinterpret_cast<uintptr_t>(m.BaseAddress) + i
                    );
                result.value = *p;
                results.push_back(result);

                std::cout << "[+] - Found value " << *p
                    << " at " << result.address << std::endl;
            }
        }
    }

    // TODO: Similar to scanForValue, but check if value is in range
    // Research: How do you efficiently check if value >= minValue && value <= maxValue?

    return results;
}

template<typename T>
void Scanner<T>::filterChanged() { 

    results.erase(
        std::remove_if(results.begin(), results.end(),
            [&](auto& r) {
                int newValue;
                memReader->readMemory(r.address, &newValue, sizeof(newValue));

                if (newValue != r.value) {
                    std::cout << "[+] - Value Changed. Old Value: " << r.value << " -> New Value: " << newValue << std::endl;
                    r.value = newValue;
                    return false; 
                }
                return true; 
            }),
        results.end()
                );
    // DONE: Go through existing results
    // DONE: Read current value at each address
    // DONE: Compare with stored value
    // DONE: Keep only results where value has changed
    // Research: How do you efficiently remove elements from a vector?
}

template<typename T>
void Scanner<T>::filterUnchanged() {

    results.erase(
        std::remove_if(results.begin(), results.end(),
            [&](auto& r) {
                int newValue;
                memReader->readMemory(r.address, &newValue, sizeof(newValue));

                if (newValue == r.value) {
                    std::cout << "[-] - Value Unchanged. Value: " << r.value << " -> New Value: " << newValue << std::endl;
                    return false;
                }
                return true;
            }),
        results.end()
                );

    // TODO: Go through existing results
    // TODO: Read current value at each address
    // TODO: Compare with stored value
    // TODO: Keep only results where value hasn't changed
}

template<typename T>
void Scanner<T>::showResults() {

    if (results.empty()) {
        std::cout << "Value not Found!" << std::endl;  
    }
    else {
        std::cout << "Found " << results.size() << " matches:" << std::endl;
        for (auto& r : results) {
            std::cout << "Address: " << std::hex << r.address << " | value: " << std::dec << r.value << std::endl;
        }
    }

    // TODO: Print results in a nice format
    // TODO: Show address, current value, maybe previous value
    // Research: How do you format addresses nicely? Hexadecimal?
    // TODO: Limit number of results shown (first 20?)
}

// Template instantiations (needed for linking)
template class Scanner<int>;
template class Scanner<float>;
template class Scanner<double>;
template class Scanner<uintptr_t>;
// TODO: Add other types you want to support