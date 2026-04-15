#include "Company.h"
#include <iostream>

Company::Company(int id, const std::string& name, const std::string& sector)
    : companyID(id), name(name), sector(sector) {
    std::cout << "[Company] Registered: " << name << " (" << sector << ")\n";
}

Company::~Company() {
    std::cout << "[Company] Removed: " << name << "\n";
}

std::shared_ptr<Stock> Company::issueStock(int stockID, const std::string& ticker,
                                            double price, int shares) {
    auto stock = std::make_shared<Stock>(stockID, ticker, price, shares);
    issuedStocks.push_back(stock);
    std::cout << "[Company] " << name << " issued stock: " << ticker << "\n";
    return stock;
}

void Company::declareDividend(double amount) const {
    std::cout << "[Company] " << name << " declares dividend: $" << amount << " per share\n";
}

void Company::displayInfo() const {
    std::cout << "  Company: " << name << " | Sector: " << sector << "\n";
    for (auto& s : issuedStocks) s->displayInfo();
}
