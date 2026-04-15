#include <iostream>
#include <iomanip>
#include <vector>
#include <memory>

#include "Person.h"
#include "User.h"
#include "Staff.h"
#include "Broker.h"
#include "Company.h"
#include "Stock.h"
#include "Portfolio.h"
#include "TradeOrder.h"
#include "Transaction.h"
#include "Complaint.h"

// ─── helpers ────────────────────────────────────────────────────────────────
static void separator(const std::string& title) {
    std::cout << "\n" << std::string(55, '=') << "\n"
              << "  " << title << "\n"
              << std::string(55, '=') << "\n";
}

// ─── Polymorphism demo ───────────────────────────────────────────────────────
// Calls the overridden displayInfo() through a base-class pointer
static void printPersonInfo(const Person& p) {
    p.displayInfo();    // virtual dispatch
}

// ─── main ────────────────────────────────────────────────────────────────────
int main() {
    std::cout << std::fixed << std::setprecision(2);

    // ── 1. Companies & Stocks ────────────────────────────────────────────────
    separator("1. COMPANIES & STOCK ISSUANCE");

    auto techCorp  = std::make_shared<Company>(1, "TechCorp",  "Technology");
    auto energyCo  = std::make_shared<Company>(2, "EnergyCo",  "Energy");

    auto tcStock   = techCorp->issueStock(101, "TECH",  150.00, 5000);
    auto enStock   = energyCo->issueStock(102, "ENRG",   75.50, 8000);

    techCorp->displayInfo();
    energyCo->displayInfo();

    // ── 2. Users (Inheritance: User → Person) ────────────────────────────────
    separator("2. USER CREATION  (Inheritance demo)");

    auto alice = std::make_shared<User>(1, "Alice",   "alice@mail.com",  "9876543210", "Premium");
    auto bob   = std::make_shared<User>(2, "Bob",     "bob@mail.com",    "9123456780", "Standard");

    // Each user gets a portfolio
    auto alicePortfolio = std::make_shared<Portfolio>(1, "2025-04-11");
    auto bobPortfolio   = std::make_shared<Portfolio>(2, "2025-04-11");
    alice->setPortfolio(alicePortfolio);
    bob->setPortfolio(bobPortfolio);

    // ── 3. Staff (Inheritance: Staff → Person) ───────────────────────────────
    separator("3. STAFF CREATION  (Inheritance demo)");

    auto staffMike = std::make_shared<Staff>(1, "Mike",  "mike@broker.com",  "Support Analyst");
    auto staffSara = std::make_shared<Staff>(2, "Sara",  "sara@broker.com",  "Compliance Officer");

    // ── 4. Broker (Inheritance: Broker → Person) ─────────────────────────────
    separator("4. BROKER CREATION  (Inheritance demo)");

    auto broker1 = std::make_shared<Broker>(1, "James Bond", "james@brokerage.com", 12);
    broker1->addManagedUser(alice);
    broker1->addManagedUser(bob);

    // ── 5. Polymorphism ───────────────────────────────────────────────────────
    separator("5. POLYMORPHISM  (virtual displayInfo)");

    // Store different derived-class objects through base-class references
    std::vector<std::shared_ptr<Person>> people = { alice, bob, staffMike, broker1 };
    for (auto& p : people) {
        printPersonInfo(*p);   // correct overridden version called each time
        std::cout << "\n";
    }

    // ── 6. Trading flow ───────────────────────────────────────────────────────
    separator("6. TRADING FLOW  (Place → Execute → Portfolio)");

    // Alice buys 10 TECH shares
    auto order1 = alice->placeOrder(10, "BUY", tcStock);
    broker1->processOrder(order1);          // Broker executes & prints receipt
    alicePortfolio->addStock(tcStock, 10);

    // Alice buys 20 ENRG shares
    auto order2 = alice->placeOrder(20, "BUY", enStock);
    broker1->processOrder(order2);
    alicePortfolio->addStock(enStock, 20);

    // Bob buys 5 TECH shares
    auto order3 = bob->placeOrder(5, "BUY", tcStock);
    broker1->processOrder(order3);
    bobPortfolio->addStock(tcStock, 5);

    // Alice views her portfolio
    separator("7. PORTFOLIO VIEW");
    alice->viewPortfolio();
    bob->viewPortfolio();

    // ── 7. Price update & portfolio revaluation ───────────────────────────────
    separator("8. STOCK PRICE UPDATE & REVALUATION");

    tcStock->updatePrice(165.00);
    enStock->updatePrice(80.00);

    std::cout << "\nAfter price update:\n";
    alice->viewPortfolio();

    // ── 8. Sell order ─────────────────────────────────────────────────────────
    separator("9. SELL ORDER");

    auto order4 = alice->placeOrder(5, "SELL", tcStock);
    broker1->processOrder(order4);
    alicePortfolio->removeStock("TECH", 5);

    alice->viewPortfolio();

    // ── 9. Cancel order ───────────────────────────────────────────────────────
    separator("10. CANCEL ORDER");

    auto order5 = bob->placeOrder(100, "BUY", enStock);
    order5->cancelOrder();
    order5->displayInfo();

    // ── 10. Dividend declaration ──────────────────────────────────────────────
    separator("11. DIVIDEND DECLARATION");

    techCorp->declareDividend(2.50);
    energyCo->declareDividend(1.75);

    // ── 11. Complaint flow ────────────────────────────────────────────────────
    separator("12. COMPLAINT FLOW");

    auto c1 = alice->fileComplaint(501, "Order Execution Delay", "2025-04-11");
    auto c2 = bob->fileComplaint(502, "Incorrect Statement",     "2025-04-11");

    broker1->handleComplaint(c1);
    staffMike->resolveComplaint(c1);
    staffSara->assignComplaint(c2, "Back-Office Team");

    c1->displayInfo();
    c2->displayInfo();

    // ── 12. Login / Logout (polymorphic virtual methods) ──────────────────────
    separator("13. LOGIN / LOGOUT  (virtual methods)");

    for (auto& p : people) {
        p->login();
        p->logout();
    }

    // ── 13. Static variable summary ───────────────────────────────────────────
    separator("14. STATIC VARIABLE SUMMARY");

    std::cout << "  Total Person instances     : " << Person::getTotalPersons()      << "\n";
    std::cout << "  Total User accounts        : " << User::getUserCount()           << "\n";
    std::cout << "  Total Staff members        : " << Staff::getStaffCount()         << "\n";
    std::cout << "  Total Brokers              : " << Broker::getBrokerCount()       << "\n";
    std::cout << "  Total Stocks listed        : " << Stock::getStockCount()         << "\n";
    std::cout << "  Total TradeOrders          : " << TradeOrder::getOrderCount()    << "\n";
    std::cout << "  Total Transactions         : " << Transaction::getTransactionCount() << "\n";
    std::cout << "  Total Open Complaints      : " << Complaint::getComplaintCount() << "\n";

    separator("15. DESTRUCTOR CHAIN  (objects going out of scope)");
    // All shared_ptrs will be released here → destructors fire automatically
    return 0;
}
