#include "Portfolio.h"
#include <iostream>

Portfolio::Portfolio(int id, const std::string& updated)
    : portfolioID(id), lastUpdated(updated) {
    std::cout << "[Portfolio] Created #" << id << "\n";
}

Portfolio::~Portfolio() {
    std::cout << "[Portfolio] Closed #" << portfolioID << "\n";
}

void Portfolio::addStock(std::shared_ptr<Stock> stock, int qty) {
    auto& entry = holdings[stock->getTicker()];
    entry.first = stock;
    entry.second += qty;
    lastUpdated = "2025-04-11";
    std::cout << "[Portfolio] Added " << qty << " x " << stock->getTicker() << "\n";
}

void Portfolio::removeStock(const std::string& ticker, int qty) {
    auto it = holdings.find(ticker);
    if (it == holdings.end()) {
        std::cout << "[Portfolio] " << ticker << " not found\n";
        return;
    }
    it->second.second -= qty;
    if (it->second.second <= 0) holdings.erase(it);
    lastUpdated = "2025-04-11";
    std::cout << "[Portfolio] Removed " << qty << " x " << ticker << "\n";
}

double Portfolio::calculateValue() const {
    double total = 0;
    for (auto& [ticker, pair] : holdings)
        total += pair.first->getPrice() * pair.second;
    return total;
}

void Portfolio::displayInfo() const {
    std::cout << "  Portfolio #" << portfolioID
              << " | Last Updated: " << lastUpdated << "\n";
    for (auto& [ticker, pair] : holdings)
        std::cout << "    " << ticker << " x" << pair.second
                  << " @ $" << pair.first->getPrice()
                  << " = $" << pair.first->getPrice() * pair.second << "\n";
    std::cout << "  Total Value: $" << calculateValue() << "\n";
}
