#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <mutex>

class Account {
private:
    int account_number;
    std::string account_holder_name;
    double balance;
    mutable std::mutex mtx;

public:
    Account(int acc_num, const std::string& name, double bal);

    void deposit(double amount);
    bool withdraw(double amount);
    
    double get_balance() const;
    int get_account_number() const;
    std::string get_account_holder_name() const;
    void display_account_info() const;
};

#endif