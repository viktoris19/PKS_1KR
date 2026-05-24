#ifndef OBSERVER_HPP
#define OBSERVER_HPP

#include <vector>
#include <algorithm>
#include <string>
#include <iostream>

class Observer {
public:
    virtual ~Observer() = default;
    virtual void onNotify(const std::string& event) = 0;
};

class Subject {
private:
    std::vector<Observer*> observers;

public:
    void attach(Observer* observer) {
        observers.push_back(observer);
    }

    void detach(Observer* observer) {
        observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
    }

    void notify(const std::string& event) {
        for (auto observer : observers) {
            observer->onNotify(event);
        }
    }
};

#endif