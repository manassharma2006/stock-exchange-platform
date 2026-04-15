#pragma once
#include <string>
#include <iostream>

class Transaction {
private:
    int transactionID;
    double executedPrice;
    std::string timestamp;
    static int transactionCount;

public:
    Transaction(int id, double price, const std::string& time);
    ~Transaction();

    void recordTransaction() const;
    void generateReceipt() const;

    int getID() const { return transactionID; }
    double getPrice() const { return executedPrice; }
    std::string getTimestamp() const { return timestamp; }

    static int getTransactionCount() { return transactionCount; }
};
