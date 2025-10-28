#ifndef PROCESS_MANAGER_H
#define PROCESS_MANAGER_H

#include <windows.h>
#include <vector>
#include <string>

struct ProcessInfo {
    DWORD pid;
    std::wstring name;

    ProcessInfo(DWORD p, const std::wstring& n) : pid(p), name(n) {}
};

class ProcessManager {
private:
    HANDLE pHandle = NULL;

public:
    ProcessManager();
    ~ProcessManager();

    // TODO: Implement these functions
    std::vector<ProcessInfo> getProcessList();
    bool attachToProcess(DWORD pid);
    bool isAttached();
    HANDLE getProcessHandle();
    void detach();
};

#endif