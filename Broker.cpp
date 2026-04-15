#include "Broker.h"
#include <iostream>

int Broker::brokerCount = 0;

Broker::Broker(int id, const std::string& name, const std::string& email, int expYears)
    : Person(name, email), brokerID(id), experienceYears(expYears) {
    brokerCount++;
    std::cout << "[Broker] Registered: " << name
              << " (" << expYears << " yrs experience)\n";
}

Broker::~Broker() {
    brokerCount--;
    std::cout << "[Broker] Deregistered: " << name << "\n";
}

void Broker::processOrder(std::shared_ptr<TradeOrder> order) {
    std::cout << "[Broker] " << name << " processing order #"
              << order->getID() << "\n";
    auto txn = order->executeOrder();
    if (txn) txn->generateReceipt();
}

void Broker::handleComplaint(std::shared_ptr<Complaint> complaint) {
    std::cout << "[Broker] " << name << " handling complaint #"
              << complaint->getID() << "\n";
    complaint->updateStatus("UNDER_REVIEW");
    complaint->addRemarks("Reviewed by broker " + name);
}

void Broker::addManagedUser(std::shared_ptr<User> user) {
    managedUsers.push_back(user);
    std::cout << "[Broker] " << name << " now manages user: "
              << user->getName() << "\n";
}

void Broker::displayInfo() const {
    std::cout << "--- Broker ---\n";
    Person::displayInfo();
    std::cout << "  Experience: " << experienceYears << " years"
              << " | Manages: " << managedUsers.size() << " users\n";
}
