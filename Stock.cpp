#include "Stock.h"

int Stock::stockCount = 0;

Stock::Stock(int id, const std::string& ticker, double price, int shares)
    : stockID(id), ticker(ticker), marketPrice(price), availableShares(shares) {
    stockCount++;
    std::cout << "[Stock] Listed: " << ticker << " @ $" << price << "\n";
}

Stock::~Stock() {
    stockCount--;
    std::cout << "[Stock] Delisted: " << ticker << "\n";
}

void Stock::updatePrice(double newPrice) {
    std::cout << "[Stock] " << ticker << " price updated: $"
              << marketPrice << " -> $" << newPrice << "\n";
    marketPrice = newPrice;
}

bool Stock::checkAvailability(int qty) const {
    return availableShares >= qty;
}

void Stock::displayInfo() const {
    std::cout << "  [" << ticker << "] Price: $" << marketPrice
              << " | Shares available: " << availableShares << "\n";
}
