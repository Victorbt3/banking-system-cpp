#ifndef BANK_H
#define BANK_H
#include <string>
#include <vector>

struct Account {
    int id;
    std::string owner;
    double balance;
};

class Bank {
public:
    Bank();
    int create_account(const std::string& owner);
    bool deposit(int id, double amount);
    bool withdraw(int id, double amount);
    Account* find(int id);
    void load(const std::string& path);
    void save(const std::string& path) const;
private:
    std::vector<Account> accounts;
    int next_id;
};
#endif // BANK_H
