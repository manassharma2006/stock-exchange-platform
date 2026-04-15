#include "Staff.h"
#include <iostream>

int Staff::staffCount = 0;

Staff::Staff(int id, const std::string& name, const std::string& email,
             const std::string& role)
    : Person(name, email), staffID(id), role(role) {
    staffCount++;
    std::cout << "[Staff] Hired: " << name << " as " << role << "\n";
}

Staff::~Staff() {
    staffCount--;
    std::cout << "[Staff] Terminated: " << name << "\n";
}

void Staff::resolveComplaint(std::shared_ptr<Complaint> complaint) {
    complaint->updateStatus("RESOLVED");
    complaint->addRemarks("Resolved by " + name);
    std::cout << "[Staff] " << name << " resolved complaint #"
              << complaint->getID() << "\n";
}

void Staff::assignComplaint(std::shared_ptr<Complaint> complaint,
                            const std::string& assignedTo) {
    complaint->updateStatus("ASSIGNED");
    complaint->addRemarks("Assigned to " + assignedTo + " by " + name);
    std::cout << "[Staff] Complaint #" << complaint->getID()
              << " assigned to " << assignedTo << "\n";
}

void Staff::displayInfo() const {
    std::cout << "--- Staff ---\n";
    Person::displayInfo();
    std::cout << "  Role: " << role << "\n";
}
