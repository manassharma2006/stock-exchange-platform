#pragma once
#include "Person.h"
#include "User.h"
#include "TradeOrder.h"
#include <vector>
#include <memory>

class Broker : public Person {
private:
    int brokerID;
    int experienceYears;
    std::vector<std::shared_ptr<User>> managedUsers;
    static int brokerCount;

public:
    Broker(int id, const std::string& name, const std::string& email, int expYears);
    ~Broker() override;

    void processOrder(std::shared_ptr<TradeOrder> order);
    void handleComplaint(std::shared_ptr<Complaint> complaint);
    void addManagedUser(std::shared_ptr<User> user);

    int getBrokerID() const { return brokerID; }
    int getExperienceYears() const { return experienceYears; }
    int getManagedUserCount() const { return (int)managedUsers.size(); }

    static int getBrokerCount() { return brokerCount; }

    void displayInfo() const override;
};
