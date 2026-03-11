#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <mutex>
#include <vector>

struct Transaction {
    std::string type;
    double amount;
    std::string timestamp;
};

class Account {
private:
    int account_number;
    std::string account_holder_name;
    std::string pin_code;
    double balance;
    mutable std::mutex mtx;
    std::vector<Transaction> transactions;

    std::string get_current_time() const;

public:
    Account(int acc_num, const std::string& name, const std::string& pin, double bal);

    void deposit(double amount, const std::string& tx_type = "Deposit");
    bool withdraw(double amount, const std::string& tx_type = "Withdrawal");
    void add_transaction_history(const std::string& type, double amount, const std::string& timestamp);
    bool authenticate(const std::string& input_pin) const;
    
    double get_balance() const;
    int get_account_number() const;
    std::string get_account_holder_name() const;
    std::string get_pin() const;
    void display_account_info() const;
    void display_transactions() const;
    std::vector<Transaction> get_transactions() const;
};

#endif