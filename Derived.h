#pragma once
#include "Base.h"


class Derived : public Base {
public:
    Derived(int value) : Base(value), m_extra(value * 2) {
        std::cout << "Derived constructor called with extra(base*2): " << m_extra << std::endl;
    }
    
    ~Derived() override {
        std::cout << "Derived destructor called" << std::endl;
    }
    
    void process() override {
        std::cout << "Derived::process called" << std::endl;
    }

#ifdef USE_DEBUG
    void getDebugInfo() const override {
        std::cout << "Derived::getDebugInfo - Value: " << m_value << ", Extra: " << m_extra << std::endl;
    }
#endif
    
    int getValue() const override {
        std::cout  << std::endl << "Derived getValue called" << std::endl;
        return m_value + m_extra;
    }
    
private:
    int m_extra;
}; 
