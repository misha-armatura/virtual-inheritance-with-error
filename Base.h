#pragma once
#include <iostream>

class Base {
public:
    Base(int value) : m_value(value) {
        std::cout << "Base constructor called with value: " << m_value << std::endl;
    }
    
    virtual ~Base() {
        std::cout << "Base destructor called" << std::endl;
    }
    
    virtual void process() {
        std::cout << "Base::process called" << std::endl;
    }

#ifdef USE_DEBUG
    virtual void getDebugInfo() const {
        std::cout << "Base::getDebugInfo - Value: " << m_value << std::endl;
    }
#endif
    
    virtual int getValue() const {
        std::cout  << std::endl << "Base getValue called" << std::endl;
        return m_value;
    }
    
protected:
    int m_value;
}; 
