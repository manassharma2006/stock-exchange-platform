#include "Person.h"

int Person::totalPersons = 0;

Person::Person(const std::string& name, const std::string& email)
    : name(name), email(email) {
    totalPersons++;
    std::cout << "[Person] Created: " << name << "\n";
}

Person::~Person() {
    totalPersons--;
    std::cout << "[Person] Destroyed: " << name << "\n";
}

void Person::login() const {
    std::cout << name << " logged in.\n";
}

void Person::logout() const {
    std::cout << name << " logged out.\n";
}

void Person::displayInfo() const {
    std::cout << "  Name : " << name << "\n"
              << "  Email: " << email << "\n";
}
