#pragma once
#include <map>
#include <memory>
#include <string>
#include "Stock.h"

class Portfolio {
private:
    int portfolioID;
    std::string lastUpdated;
    // ticker -> {Stock, quantity held}
    std::map<std::string, std::pair<std::shared_ptr<Stock>, int>> holdings;

public:
    Portfolio(int id, const std::string& updated);
    ~Portfolio();

    void addStock(std::shared_ptr<Stock> stock, int qty);
    void removeStock(const std::string& ticker, int qty);
    double calculateValue() const;

    void displayInfo() const;
};
