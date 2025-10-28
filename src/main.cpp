#include "../include/ProcessManager.h"
#include "../include/MemoryReader.h"
#include "../include/Scanner.h"
#include <iostream>
#include <limits>
//#include "gui/gui.h"
#include <thread>

int getIntInput(const std::string& prompt) {

    int promptBuffer;
    std::cout << prompt << std::endl;
    std::cin >> promptBuffer;

    if (promptBuffer >= 0 && promptBuffer <= 6) {
        return promptBuffer;
    }

    // TODO: Safely get integer input from user
    // TODO: Handle invalid input (letters instead of numbers)
    // Research: How do you validate console input in C++?
    return 0;
}

void waitForEnter() {
    std::cout << "\nPress ENTER to continue...";
    std::cin.get();
}


int main() {
    std::cout << "Memory Scanner v1.0\n";
    std::cout << "===================\n";

    // DONE: Create ProcessManager instance
    ProcessManager processmgr;
    auto processList = processmgr.getProcessList();
    HANDLE currentProcHandle = NULL;

    int i = 1;
    for (const auto& p : processList) {
        std::wcout << i << " | PID: " << p.pid << " | Name: " << p.name << std::endl;
        i++;
    }
    // DONE: Get list of processes
    // DONE: Display processes to user (with numbers for selection)
    // DONE: How do you display a numbered list nicely?

    bool hasSelected = false;

    while (!hasSelected) {

        int processSeclection = 0;
        std::cout << "Select a Process Number: ";
        std::cin >> processSeclection;

        if (processSeclection > i || processSeclection <= 0) {
            std::cout << "[!] - Incorrect Selection, number not in list." << std::endl;
        }
        else {
            auto& processToAttach = processList[processSeclection - 1];
            processmgr.attachToProcess(processToAttach.pid);
            break;
        }

    }

    if (processmgr.isAttached()) {
        std::cout << "Handle is Attatched" << std::endl;
    }


    // DONE: Get user's process selection
    // Research: How do you safely read an integer from console?
    // DONE: Validate user input (check bounds)

    // DONE: Attach to selected process
    // DONE: Check if attachment was successful

    // DONE: Create MemoryReader with process handle
    // DONE: Scan memory regions

    MemoryReader memReader(processmgr.getProcessHandle());
    memReader.scanMemoryRegions();

    Scanner<int> scanner(&memReader);
    // DONE: Create Scanner with MemoryReader

    // Main loop
    while (true) {
        // TODO: Show menu options
        // 1. Scan for exact value
        // 2. Scan for range
        // 3. Filter changed values
        // 4. Filter unchanged values
        // 5. Show results
        // 6. Write to memory
        // 0. Exit
        std::cout << "Danny's Scanner \n====================\n1. Scan for Exact Value \n2. Scan for Range \n3. Filter Changed Values \n4. Filter Unchanged Values \n5. Show Results \n6. Write to Memory. \n0. Exit" << std::endl;

        int userChoise = getIntInput("Select an Option 0-6: ");
        switch (userChoise) {
            case 0:
                return 0;
                break;
            case 1:
                int targetValue;
                std::cout << "Enter Value to scan for: ";
                std::cin >> targetValue;

                scanner.scanForValue(targetValue);

                waitForEnter();
                break;
            case 2:
                int minValue, maxValue;
                std::cout << "Enter Minimum Value to Scan for: " << std::endl;
                std::cin >> minValue;

                std::cout << "Enter Max Value to Scan for: " << std::endl;
                std::cin >> maxValue;

                scanner.scanForRange(minValue, maxValue);

                waitForEnter();
                break;

            case 3:
                scanner.filterChanged();

                waitForEnter();
                break;
            case 4:
                scanner.filterUnchanged();

                waitForEnter();
                break;
            case 5:
                scanner.showResults();

                waitForEnter();
                break;
            case 6:
                uintptr_t address;
                int data;

                std::cout << "Input Address to Write: " << std::endl;
                std::cin >> std::hex >> address;

                std::cout << "Input Value: " << std::endl;
                std::cin >> std::dec >> data;

                memReader.writeMemory((LPVOID)address, &data, sizeof(int));

                waitForEnter();
                break;
        }

        // DONE: Get user choice
        // TODO: Handle each menu option
        // Research: How do you create a clean menu system?

        // TODO: Handle invalid input gracefully
    }

    //guiThread.join();
    return 0;
}

// Helper functions you might want to add:
void clearScreen() {
    // TODO: Clear console screen
    // Research: system("cls") or better alternatives?
}


