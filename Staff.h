#pragma once
#include "Person.h"
#include "Complaint.h"
#include <memory>

class Staff : public Person {
private:
    int staffID;
    std::string role;
    static int staffCount;

public:
    Staff(int id, const std::string& name, const std::string& email,
          const std::string& role);
    ~Staff() override;

    void resolveComplaint(std::shared_ptr<Complaint> complaint);
    void assignComplaint(std::shared_ptr<Complaint> complaint, const std::string& assignedTo);

    int getStaffID() const { return staffID; }
    std::string getRole() const { return role; }

    static int getStaffCount() { return staffCount; }

    void displayInfo() const override;
};
