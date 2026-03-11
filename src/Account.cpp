#include "../include/Account.h"
#include <iostream>
#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <cstdint>

Account::Account(int acc_num, const std::string& name, const std::string& pin, double bal)
    : account_number(acc_num),
      account_holder_name(name),
      pin_code(pin),
      balance(bal) {}

bool Account::authenticate(const std::string& input_pin) const {
    std::lock_guard<std::mutex> lock(mtx);
    return pin_code == input_pin;
}

std::string Account::get_pin() const {
    std::lock_guard<std::mutex> lock(mtx);
    return pin_code;
}

std::string Account::get_current_time() const {
    auto now = std::chrono::system_clock::now();
    std::time_t now_t = std::chrono::system_clock::to_time_t(now);
    std::tm* now_tm = std::localtime(&now_t);
    char buf[80];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", now_tm);
    return std::string(buf);
}

void Account::deposit(double amount, const std::string& tx_type) {
    if(amount <= 0) return;

    std::lock_guard<std::mutex> lock(mtx);
    balance += amount;
    transactions.push_back({tx_type, amount, get_current_time()});
}

bool Account::withdraw(double amount, const std::string& tx_type) {
    if(amount <= 0) return false;
    std::lock_guard<std::mutex> lock(mtx); 
    
    if(balance < amount) 
        return false;

    balance -= amount;
    transactions.push_back({tx_type, amount, get_current_time()});
    return true;
}

void Account::add_transaction_history(const std::string& type, double amount, const std::string& timestamp) {
    std::lock_guard<std::mutex> lock(mtx);
    transactions.push_back({type, amount, timestamp});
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
    std::cout << "Balance: Rs." << balance << "\n";
}

void Account::display_transactions() const {
    std::lock_guard<std::mutex> lock(mtx);
    std::cout << "--- Transaction History for Account " << account_number << " ---\n";
    if (transactions.empty()) {
        std::cout << "No transactions found.\n";
    } else {
        for (const auto& txn : transactions) {
            std::cout << "[" << txn.timestamp << "] " << txn.type << " : $" << txn.amount << "\n";
        }
    }
    std::cout << "------------------------------------------\n";
}

std::vector<Transaction> Account::get_transactions() const {
    std::lock_guard<std::mutex> lock(mtx);
    return transactions;
}