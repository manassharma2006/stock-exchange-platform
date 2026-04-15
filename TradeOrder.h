#pragma once
#include <string>
#include <memory>
#include "Stock.h"
#include "Transaction.h"

class TradeOrder {
private:
    int orderID;
    int quantity;
    std::string orderType;   // "BUY" or "SELL"
    std::string status;      // "PENDING", "EXECUTED", "CANCELLED"
    std::shared_ptr<Stock> stock;
    static int orderCount;

public:
    TradeOrder(int id, int qty, const std::string& type, std::shared_ptr<Stock> stock);
    ~TradeOrder();

    std::shared_ptr<Transaction> executeOrder();
    void cancelOrder();

    int getID() const { return orderID; }
    std::string getStatus() const { return status; }
    std::string getType() const { return orderType; }
    int getQuantity() const { return quantity; }

    static int getOrderCount() { return orderCount; }
    void displayInfo() const;
};
