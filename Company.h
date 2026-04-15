#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Stock.h"

class Company {
private:
    int companyID;
    std::string name;
    std::string sector;
    std::vector<std::shared_ptr<Stock>> issuedStocks;

public:
    Company(int id, const std::string& name, const std::string& sector);
    ~Company();

    std::shared_ptr<Stock> issueStock(int stockID, const std::string& ticker,
                                      double price, int shares);
    void declareDividend(double amount) const;

    int getID() const { return companyID; }
    std::string getName() const { return name; }
    const std::vector<std::shared_ptr<Stock>>& getStocks() const { return issuedStocks; }

    void displayInfo() const;
};
