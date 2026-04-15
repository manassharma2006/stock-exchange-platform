#include "Transaction.h"

int Transaction::transactionCount = 0;

Transaction::Transaction(int id, double price, const std::string& time)
    : transactionID(id), executedPrice(price), timestamp(time) {
    transactionCount++;
    std::cout << "[Transaction] Created #" << id << " @ $" << price << "\n";
}

Transaction::~Transaction() {
    transactionCount--;
    std::cout << "[Transaction] Archived #" << transactionID << "\n";
}

void Transaction::recordTransaction() const {
    std::cout << "[Transaction] Recorded: ID=" << transactionID
              << " | Price=$" << executedPrice
              << " | Time=" << timestamp << "\n";
}

void Transaction::generateReceipt() const {
    std::cout << "======= RECEIPT =======\n"
              << "  Transaction ID : " << transactionID << "\n"
              << "  Executed Price : $" << executedPrice << "\n"
              << "  Timestamp      : " << timestamp << "\n"
              << "=======================\n";
}
