#include "User.h"
#include <iostream>

int User::userCount = 0;

User::User(int id, const std::string& name, const std::string& email,
           const std::string& contact, const std::string& accType)
    : Person(name, email), userID(id), contactNumber(contact), accountType(accType) {
    userCount++;
    std::cout << "[User] Account created: " << name
              << " [" << accType << "]\n";
}

User::~User() {
    userCount--;
    std::cout << "[User] Account closed: " << name << "\n";
}

std::shared_ptr<TradeOrder> User::placeOrder(int qty, const std::string& type,
                                               std::shared_ptr<Stock> stock) {
    static int orderIDCounter = 1;
    auto order = std::make_shared<TradeOrder>(orderIDCounter++, qty, type, stock);
    orders.push_back(order);
    std::cout << "[User] " << name << " placed a " << type << " order.\n";
    return order;
}

void User::viewPortfolio() const {
    std::cout << "[User] " << name << "'s Portfolio:\n";
    if (portfolio) portfolio->displayInfo();
    else std::cout << "  (no portfolio assigned)\n";
}

std::shared_ptr<Complaint> User::fileComplaint(int cid, const std::string& type,
                                                 const std::string& date) {
    auto c = std::make_shared<Complaint>(cid, type, date);
    complaints.push_back(c);
    std::cout << "[User] " << name << " filed complaint #" << cid << "\n";
    return c;
}

void User::displayInfo() const {
    std::cout << "--- User ---\n";
    Person::displayInfo();
    std::cout << "  Contact: " << contactNumber
              << " | Account: " << accountType << "\n";
}
