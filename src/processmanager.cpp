#include "../include/ProcessManager.h"
#include <tlhelp32.h>
#include <iostream>

ProcessManager::ProcessManager() {
    // TODO: Initialize any member variables
    // Research: What do you need to track? Process handle? Current PID?
    int pID = 0;
    int currentpID = 0;
}

ProcessManager::~ProcessManager() {
    // TODO: Clean up resources
    // Research: What needs to be closed? Process handles?
}

std::vector<ProcessInfo> ProcessManager::getProcessList() {

    std::vector<ProcessInfo> processes;

    // TODO: Use CreateToolhelp32Snapshot to get process list
    HANDLE snapShot;
    PROCESSENTRY32 processEntry;
    DWORD pid = 0;


    snapShot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapShot == INVALID_HANDLE_VALUE) {
        printf("Invalid Handle value");
    }

    processEntry.dwSize = sizeof(PROCESSENTRY32);
    
    if (!Process32First(snapShot, &processEntry)) {

        CloseHandle(snapShot);
        std::cout << "[-] - Failed to retreive information of first process!" << std::endl;
        std::cout << GetLastError() << std::endl;
    }

    do {
        //std::wcout << processEntry.th32ProcessID << " " << processEntry.szExeFile << " " << processEntry.cntThreads << " " << processEntry.th32ParentProcessID << std::endl;
        processes.emplace_back(processEntry.th32ProcessID, processEntry.szExeFile);
    } while (Process32Next(snapShot, &processEntry));

    CloseHandle(snapShot);
    return processes;

    // DONE: What parameters does CreateToolhelp32Snapshot need?
    // DONE: Loop through processes with Process32First and Process32Next
    // DONE: What is PROCESSENTRY32 structure?
    // DONE: Add each process to the vector
    // DONE: Don't forget to close the snapshot handle
}

bool ProcessManager::attachToProcess(DWORD pid) {

    pHandle = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ | PROCESS_VM_WRITE,
        false, pid);


    if (pHandle == NULL) {
        std::cout << "Failed to Open Process! Error: " << GetLastError() << std::endl;
        return false;
    }

    std::cout << "[+] - Successfully Opened Process" << std::endl;


    return true;

    // DONE: Use OpenProcess to get handle to target process
    // DONE: What access rights do you need? PROCESS_VM_READ? PROCESS_VM_WRITE?
    // DONE: Store the process handle as member variable
    // DONE: Return true if successful, false if failed
    // DONE: How to check if OpenProcess succeeded?
}

bool ProcessManager::isAttached() {
    // TODO: Check if you currently have a valid process handle
    // Research: How to check if a HANDLE is valid?
    if (pHandle == INVALID_HANDLE_VALUE) {
        return false;
    }

    return true; // placeholder
}

HANDLE ProcessManager::getProcessHandle() {
    // TODO: Return the stored process handle
    // Research: Should you return a copy or the actual handle?
    HANDLE processHandle = pHandle;

    return processHandle; // placeholder
}

void ProcessManager::detach() {
    // TODO: Close the process handle and reset member variables
    // Research: What function closes a process handle?
}