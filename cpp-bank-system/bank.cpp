#include "bank.h"
#include <fstream>
#include <sstream>
#include <iostream>

Bank::Bank(): next_id(1) {}

int Bank::create_account(const std::string& owner) {
    Account a{next_id++, owner, 0.0};
    accounts.push_back(a);
    return a.id;
}

bool Bank::deposit(int id, double amount) {
    for (auto &a : accounts) if (a.id == id) { a.balance += amount; return true; }
    return false;
}

bool Bank::withdraw(int id, double amount) {
    for (auto &a : accounts) if (a.id == id) {
        if (a.balance < amount) return false;
        a.balance -= amount; return true;
    }
    return false;
}

Account* Bank::find(int id) {
    for (auto &a : accounts) if (a.id == id) return &a;
    return nullptr;
}

void Bank::load(const std::string& path) {
    std::ifstream in(path);
    if (!in) return;
    accounts.clear();
    int id; std::string owner; double bal;
    while (in >> id) {
        in.ignore(1);
        std::getline(in, owner, '|');
        in >> bal;
        accounts.push_back({id, owner, bal});
        if (id >= next_id) next_id = id + 1;
    }
}

void Bank::save(const std::string& path) const {
    std::ofstream out(path);
    for (const auto &a : accounts) {
        out << a.id << '|' << a.owner << '|' << a.balance << "\\n";
    }
}
