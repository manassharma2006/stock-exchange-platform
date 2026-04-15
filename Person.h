#pragma once
#include <string>
#include <iostream>

class Person {
protected:
    std::string name;
    std::string email;
    static int totalPersons;

public:
    Person(const std::string& name, const std::string& email);
    virtual ~Person();

    virtual void login() const;
    virtual void logout() const;

    std::string getName() const { return name; }
    std::string getEmail() const { return email; }

    static int getTotalPersons() { return totalPersons; }

    virtual void displayInfo() const;
};
