#include "Derived.h"

// This function returns a created Derived object
// It will be compiled either with USE_DEBUG or without it
#ifdef USE_DEBUG
extern "C" Base* createDerivedWithDebug(int value) {
    return new Derived(value);
}

extern "C" void printDebugInfo(Base* obj) {
    std::cout << "LibWithDebug: Call getValue(): " << obj->getValue() << std::endl;
    std::cout << "LibWithDebug: Call getDebugInfo()" << std::endl;
    obj->getDebugInfo();
    std::cout << "LibWithDebug: Call process()" << std::endl;
    obj->process();
}
#else
extern "C" Base* createDerivedWithoutDebug(int value) {
    return new Derived(value);
}

extern "C" void processWithoutDebug(Base* obj) {
    std::cout << "LibWithoutDebug: Call getValue(): " << obj->getValue() << std::endl;
    std::cout << "LibWithoutDebug: Call process()" << std::endl;
    obj->process();
}
#endif

extern "C" void destroy(Base* obj) {
    delete obj;
} 

