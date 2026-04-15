#include "TradeOrder.h"
#include <iostream>
#include <stdexcept>

int TradeOrder::orderCount = 0;

TradeOrder::TradeOrder(int id, int qty, const std::string& type, std::shared_ptr<Stock> stk)
    : orderID(id), quantity(qty), orderType(type), status("PENDING"), stock(stk) {
    orderCount++;
    std::cout << "[TradeOrder] Created #" << id << " [" << type << "] x" << qty
              << " of " << stk->getTicker() << "\n";
}

TradeOrder::~TradeOrder() {
    orderCount--;
    std::cout << "[TradeOrder] Closed order #" << orderID << "\n";
}

std::shared_ptr<Transaction> TradeOrder::executeOrder() {
    if (status != "PENDING") {
        std::cout << "[TradeOrder] Order #" << orderID << " already " << status << "\n";
        return nullptr;
    }
    if (orderType == "BUY" && !stock->checkAvailability(quantity)) {
        std::cout << "[TradeOrder] Insufficient shares for BUY order #" << orderID << "\n";
        status = "CANCELLED";
        return nullptr;
    }
    double execPrice = stock->getPrice() * quantity;
    if (orderType == "BUY")  stock->reduceShares(quantity);
    else                     stock->addShares(quantity);

    status = "EXECUTED";
    std::cout << "[TradeOrder] Executed order #" << orderID
              << " total=$" << execPrice << "\n";

    auto txn = std::make_shared<Transaction>(orderID * 100, execPrice, "2025-04-11 10:30:00");
    txn->recordTransaction();
    return txn;
}

void TradeOrder::cancelOrder() {
    if (status == "EXECUTED") {
        std::cout << "[TradeOrder] Cannot cancel executed order #" << orderID << "\n";
        return;
    }
    status = "CANCELLED";
    std::cout << "[TradeOrder] Cancelled order #" << orderID << "\n";
}

void TradeOrder::displayInfo() const {
    std::cout << "  Order #" << orderID << " [" << orderType << "] x" << quantity
              << " of " << stock->getTicker() << " | Status: " << status << "\n";
}
