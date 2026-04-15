#pragma once
#include "Person.h"
#include "Portfolio.h"
#include "TradeOrder.h"
#include "Complaint.h"
#include <vector>
#include <memory>

class User : public Person {
private:
    int userID;
    std::string contactNumber;
    std::string accountType;
    std::shared_ptr<Portfolio> portfolio;
    std::vector<std::shared_ptr<TradeOrder>> orders;
    std::vector<std::shared_ptr<Complaint>> complaints;
    static int userCount;

public:
    User(int id, const std::string& name, const std::string& email,
         const std::string& contact, const std::string& accType);
    ~User() override;

    std::shared_ptr<TradeOrder> placeOrder(int qty, const std::string& type,
                                            std::shared_ptr<Stock> stock);
    void viewPortfolio() const;
    std::shared_ptr<Complaint> fileComplaint(int cid, const std::string& type,
                                              const std::string& date);

    void setPortfolio(std::shared_ptr<Portfolio> p) { portfolio = p; }
    std::shared_ptr<Portfolio> getPortfolio() const { return portfolio; }
    int getUserID() const { return userID; }

    static int getUserCount() { return userCount; }

    void displayInfo() const override;
};
