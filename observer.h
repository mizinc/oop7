#ifndef OBSERVER_H
#define OBSERVER_H

#include <string>
#include <iostream>

class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(const std::string& event) = 0;
};

class ConsoleObserver : public Observer {
public:
    void update(const std::string& event) override {
        std::cout << "[LOG] " << event << std::endl;
    }
};

#endif
