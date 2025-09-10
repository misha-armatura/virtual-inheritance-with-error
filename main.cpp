#include <iostream>
#include "Base.h"

// Function declarations from libraries
extern "C" Base* createDerivedWithDebug(int value);    // From LibWithDebug
extern "C" Base* createDerivedWithoutDebug(int value); // From LibWithoutDebug
extern "C" void printDebugInfo(Base* obj);             // From LibWithDebug
extern "C" void processWithoutDebug(Base* obj);        // From LibWithoutDebug
extern "C" void destroy(Base* obj);                    // From both libraries

// Function to demonstrate the virtual table issue
void demonstrateVtableIssue() {
    std::cout << "\n=== Demonstrating virtual table issue ===" << std::endl;
    
    // Create an object from the library WITH DEBUG
    std::cout << "\nCreating object from library with USE_DEBUG:" << std::endl;
    Base* objWithDebug = createDerivedWithDebug(42);
    
    // Create an object from the library WITHOUT DEBUG
    std::cout << "\nCreating object from library without USE_DEBUG:" << std::endl;
    Base* objWithoutDebug = createDerivedWithoutDebug(100);
    
    // Use functions from the library with USE_DEBUG
    std::cout << "\nWorking with library where USE_DEBUG is enabled:" << std::endl;
    printDebugInfo(objWithDebug);     // Correct call
    printDebugInfo(objWithoutDebug);  // Potential issue - different offset in vtable!
    
    // Use functions from the library without USE_DEBUG
    std::cout << "\nWorking with library where USE_DEBUG is disabled:" << std::endl;
    processWithoutDebug(objWithDebug);     // Potential issue
    processWithoutDebug(objWithoutDebug);  // Correct call
    
    // Free memory
    std::cout << "\nFreeing memory:" << std::endl;
    destroy(objWithDebug);
    destroy(objWithoutDebug);
}

int main() {
    std::cout << "Demonstrate issue with virtual table" << std::endl;
    demonstrateVtableIssue();
    
    return 0;
} 
