#include "../include/MemoryReader.h"
#include "../include/processmanager.h"
#include <iostream>

MemoryReader::MemoryReader(HANDLE handle) {
    processHandle = handle;
    // DONE: Store the process handle
    // TODO: Initialize any other member variables
    // TODO: Should you scan memory regions immediately or wait?
}

MemoryReader::~MemoryReader() {
    // TODO: Clean up any allocated resources
    // Research: Do you need to close anything? Free any memory?
}

bool MemoryReader::readMemory(LPVOID address, void* buffer, size_t size) {
    SIZE_T bytesRead = 0;

    if (ReadProcessMemory(processHandle, address, buffer, size, &bytesRead) && bytesRead == size) {
        std::cout << "[+] - Successfully read: " << processHandle << " | Address: " << address << " | Value: " << buffer << std::endl;
        return true;
    }
    else {
        std::cout << "[-] - Failed to Read Memory! Error: " << GetLastError() << std::endl;
        return false;
    }

    // DONE: Use ReadProcessMemory to read from target process
    // DONE: What parameters does ReadProcessMemory need?
    // DONE: Check if the read was successful
    // DONE: Handle errors appropriately
    // Research: What does ReadProcessMemory return on success/failure?

    return false; // placeholder
}

std::vector<MEMORY_BASIC_INFORMATION> MemoryReader::getMemoryRegions() {
    // TODO: Return the stored memory regions
    // Research: Should you rescan each time or cache the results?

    return memoryRegions; // placeholder
}

void MemoryReader::scanMemoryRegions() {

    memoryRegions.clear();
    LPCBYTE addr = nullptr;
    MEMORY_BASIC_INFORMATION mbi;

    while (VirtualQueryEx(processHandle, addr, &mbi, sizeof(mbi)) == sizeof(mbi)) {
        if (mbi.State == MEM_COMMIT &&
            !(mbi.Protect & PAGE_NOACCESS) &&
            !(mbi.Protect & PAGE_GUARD)) {

            // Only add if region is actually readable
            if (mbi.Protect & (PAGE_READONLY | PAGE_READWRITE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE)) {
                memoryRegions.push_back(mbi);
                std::cout << "[+] Region: Base=" << mbi.BaseAddress
                    << " Size=" << mbi.RegionSize
                    << " Protect=" << std::hex << mbi.Protect << std::dec << std::endl;
            }
        }

        addr = static_cast<LPCBYTE>(mbi.BaseAddress) + mbi.RegionSize;
    }

    // DONE: Use VirtualQueryEx to enumerate memory regions
    // DONE: How do you iterate through all memory regions?
    // DONE: Filter for readable/writable regions only
    // Research: What memory protection flags indicate readable memory?
    // DONE: Store results in member variable

    // Hint: You'll need a loop that calls VirtualQueryEx repeatedly
    // Research: How do you know when you've reached the end of address space?
}