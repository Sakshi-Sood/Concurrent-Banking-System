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

bool Account::is_valid_pin(const std::string& pin) {
    if (pin.length() != 4) return false;
    for (char c : pin) {
        if (!std::isdigit(c)) return false;
    }
    return true;
}

bool Account::authenticate(const std::string& input_pin) const {
    std::lock_guard<std::mutex> lock(mtx);
    return pin_code == input_pin;
}

void Account::serialize(std::ostream& out) const {
    std::lock_guard<std::mutex> lock(mtx);
    out << "ACC," << account_number << ","
        << account_holder_name << ","
        << pin_code << ","
        << balance << "\n";
             
    for (const auto& txn : transactions) {
        out << "TXN," << account_number << ","
            << txn.type << ","
            << txn.amount << ","
            << txn.timestamp << "\n";
    }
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

bool Account::transfer_to(Account& receiver, double amount) {
    if (this == &receiver) return false;
    if (amount <= 0) return false;

    // Securely lock both mutexes simultaneously to completely prevent deadlocks 
    // Adopt the mutexes into lock guards to ensure they are properly released when the function exits
    std::lock(mtx, receiver.mtx);
    std::lock_guard<std::mutex> lock1(mtx, std::adopt_lock);
    std::lock_guard<std::mutex> lock2(receiver.mtx, std::adopt_lock);

    if (balance < amount) 
        return false;

    balance -= amount;
    receiver.balance += amount;

    std::string timestamp = get_current_time();
    transactions.push_back({"Transfer Out to ID " + std::to_string(receiver.account_number), amount, timestamp});
    receiver.transactions.push_back({"Transfer In from ID " + std::to_string(account_number), amount, timestamp});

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
    std::cout << "Balance: $" << std::fixed << std::setprecision(2) << balance << "\n";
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