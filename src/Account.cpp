#include "../include/Account.h"
#include <iostream>

Account::Account(int acc_num, const std::string& name, double bal)
    : account_number(acc_num),
      account_holder_name(name),
      balance(bal) {}

void Account::deposit(double amount) {
    if(amount <= 0) return;

    std::lock_guard<std::mutex> lock(mtx);
    balance += amount;
}

bool Account::withdraw(double amount) {
    if(amount <= 0) return false;
    std::lock_guard<std::mutex> lock(mtx); 
    
    if(balance < amount) 
        return false;

    balance -= amount;
    return true;
}

double Account::get_balance() const {
    std::lock_guard<std::mutex> lock(mtx);
    return balance;
}

int Account::get_account_number() const {
    return account_number;
}

std::string Account::get_account_holder_name() const {
    return account_holder_name;
}

void Account::display_account_info() const {
    std::lock_guard<std::mutex> lock(mtx);
    std::cout << "Account Number: " << account_number << "\n";
    std::cout << "Account Holder Name: " << account_holder_name << "\n";
    std::cout << "Balance: " << balance << "\n";
}