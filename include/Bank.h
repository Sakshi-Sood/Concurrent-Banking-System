#ifndef BANK_H
#define BANK_H

#include <unordered_map>
#include <memory>
#include <mutex>
#include <string>
#include "Account.h"

class Bank {
private:
    std::unordered_map<int, std::shared_ptr<Account>> accounts;
    mutable std::mutex bank_mtx;
    std::string db_filename;

    void save_database();
    void load_database();

public:
    Bank(const std::string& filename = "bank_database.txt");
    ~Bank();

    void create_account(int id, const std::string& name, double balance);

    bool deposit(int id, double amount);
    bool withdraw(int id, double amount);
    bool transfer(int from_id, int to_id, double amount);

    double get_balance(int id) const;
    void display_all_accounts() const;
    void display_transaction_history(int id) const;
};

#endif