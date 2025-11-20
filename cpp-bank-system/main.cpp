#include <iostream>
#include "bank.h"

int main() {
    Bank bank;
    bank.load("bank.db");
    std::cout << "=== Simple Bank System ===\\n";
    while (true) {
        std::cout << "\\n1) Create account\\n2) Deposit\\n3) Withdraw\\n4) View\\n5) Exit\\nChoose: ";
        int c; if(!(std::cin>>c)) break;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\\n');
        if (c==1) {
            std::string name; std::cout << "Owner name: "; std::getline(std::cin, name);
            int id = bank.create_account(name);
            std::cout << "Created account ID: " << id << "\\n";
        } else if (c==2) {
            int id; double amt; std::cout << "ID: "; std::cin>>id; std::cout << "Amount: "; std::cin>>amt;
            if (bank.deposit(id, amt)) std::cout << "Deposited.\\n"; else std::cout << "Account not found.\\n";
        } else if (c==3) {
            int id; double amt; std::cout << "ID: "; std::cin>>id; std::cout << "Amount: "; std::cin>>amt;
            if (bank.withdraw(id, amt)) std::cout << "Withdrawn.\\n"; else std::cout << "Failed (insufficient or not found).\\n";
        } else if (c==4) {
            int id; std::cout << "ID: "; std::cin>>id;
            auto a = bank.find(id);
            if (a) std::cout << "Account " << a->id << " ("<< a->owner <<") Balance: "<< a->balance <<"\n";
            else std::cout<<"Not found\n";
        } else break;
    }
    bank.save("bank.db");
    return 0;
}
