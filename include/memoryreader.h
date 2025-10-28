#ifndef MEMORY_READER_H
#define MEMORY_READER_H

#include <windows.h>
#include <vector>
#include <iostream>

class MemoryReader {
private:
    HANDLE processHandle = NULL;
    std::vector<MEMORY_BASIC_INFORMATION> memoryRegions;
    // TODO: Add members for memory regions

public:
    MemoryReader(HANDLE handle);
    ~MemoryReader();

    // TODO: Implement these functions
    bool readMemory(LPVOID address, void* buffer, size_t size);
    
    template<typename T>
    bool writeMemory(LPVOID address, const T* data, size_t size)
    {
        SIZE_T bytesWritten = 0;
        if (WriteProcessMemory(processHandle, address, data, size, &bytesWritten) && bytesWritten == size) {
            std::cout << "[+] - Successfully Written Memory | Handle: " << processHandle
                << " | Address: " << address
                << " | New Value: " << *data << std::endl;
            return true;
        }
        else {
            std::cout << "[-] - Failed to Write Memory! Error: " << GetLastError() << std::endl;
            return false;
        }
    }

    std::vector<MEMORY_BASIC_INFORMATION> getMemoryRegions();
    void scanMemoryRegions();

    const std::vector<MEMORY_BASIC_INFORMATION>& getMemoryRegions() const {
        return memoryRegions;
    }
};

#endif