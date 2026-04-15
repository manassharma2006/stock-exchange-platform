#pragma once
#include <string>
#include <iostream>

class Stock {
private:
    int stockID;
    std::string ticker;
    double marketPrice;
    int availableShares;
    static int stockCount;

public:
    Stock(int id, const std::string& ticker, double price, int shares);
    ~Stock();

    void updatePrice(double newPrice);
    bool checkAvailability(int qty) const;

    int getID() const { return stockID; }
    std::string getTicker() const { return ticker; }
    double getPrice() const { return marketPrice; }
    int getAvailableShares() const { return availableShares; }

    void reduceShares(int qty) { availableShares -= qty; }
    void addShares(int qty)    { availableShares += qty; }

    static int getStockCount() { return stockCount; }

    void displayInfo() const;
};
