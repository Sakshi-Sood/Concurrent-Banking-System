#include "../include/Bank.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>
#include <algorithm>

Bank::Bank(const std::string& filename) : db_filename(filename) {
    load_database();
}

Bank::~Bank() {
    save_database();
}

void Bank::load_database() {
    std::ifstream file(db_filename);
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string first_token;
        if (!std::getline(ss, first_token, ',')) continue;
        
        if (first_token == "ACC") {
            std::string id_str, name, balance_str;
            if (std::getline(ss, id_str, ',') &&
                std::getline(ss, name, ',') &&
                std::getline(ss, balance_str, ',')) {
                
                try {
                    int id = std::stoi(id_str);
                    double balance = std::stod(balance_str);
                    accounts[id] = std::make_shared<Account>(id, name, balance);
                } catch (const std::exception& e) {}
            }
        } else if (first_token == "TXN") {
            std::string id_str, type, amount_str, timestamp;
            if (std::getline(ss, id_str, ',') &&
                std::getline(ss, type, ',') &&
                std::getline(ss, amount_str, ',') &&
                std::getline(ss, timestamp)) {
                
                // Cleanup carriage returns (Windows compat)
                timestamp.erase(std::remove(timestamp.begin(), timestamp.end(), '\r'), timestamp.end());

                try {
                    int id = std::stoi(id_str);
                    double amount = std::stod(amount_str);
                    if (accounts.find(id) != accounts.end()) {
                        accounts[id]->add_transaction_history(type, amount, timestamp);
                    }
                } catch (const std::exception& e) {}
            }
        } else if (std::isdigit(first_token[0])) {
            // Legacy Database Support
            std::string name, balance_str;
            if (std::getline(ss, name, ',') &&
                std::getline(ss, balance_str, ',')) {
                try {
                    int id = std::stoi(first_token);
                    double balance = std::stod(balance_str);
                    accounts[id] = std::make_shared<Account>(id, name, balance);
                } catch (const std::exception& e) {}
            }
        }
    }
}

void Bank::save_database() {
    std::lock_guard<std::mutex> lock(bank_mtx);
    std::ofstream file(db_filename, std::ios::trunc);
    if (!file.is_open()) {
        std::cerr << "Failed to open database file for saving.\n";
        return;
    }

    for (const auto& pair : accounts) {
        std::shared_ptr<Account> acc = pair.second;
        file << "ACC," << acc->get_account_number() << ","
             << acc->get_account_holder_name() << ","
             << acc->get_balance() << "\n";
             
        for (const auto& txn : acc->get_transactions()) {
            file << "TXN," << acc->get_account_number() << ","
                 << txn.type << ","
                 << txn.amount << ","
                 << txn.timestamp << "\n";
        }
    }
}

void Bank::create_account(int id, const std::string& name, double balance){
    {
        std::lock_guard<std::mutex> lock(bank_mtx);
        auto it = accounts.find(id);
        if(it != accounts.end()){
            std::cout << "Account already exists.\n";
            return;
        }
        accounts.emplace(id, std::make_shared<Account>(id, name, balance));
    }
    save_database();
}

bool Bank::deposit(int id, double amount) {
    std::shared_ptr<Account> acc;
    {
        std::lock_guard<std::mutex> lock(bank_mtx);
        auto it = accounts.find(id);
        if(it == accounts.end()) return false;
        acc = it->second;
    }

    acc->deposit(amount);
    save_database();
    return true;
}

bool Bank::withdraw(int id, double amount) {
    std::shared_ptr<Account> acc;
    {
        std::lock_guard<std::mutex> lock(bank_mtx);
        auto it = accounts.find(id);
        if(it == accounts.end()) return false;
        acc = it->second;
    }

    bool success = acc->withdraw(amount);
    if (success) {
        save_database();
    }
    return success;
}

bool Bank::transfer(int from_id, int to_id, double amount) {
    if (from_id == to_id) return false;
    
    std::shared_ptr<Account> acc_from;
    std::shared_ptr<Account> acc_to;
    {
        std::lock_guard<std::mutex> lock(bank_mtx);
        auto it1 = accounts.find(from_id);
        auto it2 = accounts.find(to_id);
        if (it1 == accounts.end() || it2 == accounts.end()) return false;
        acc_from = it1->second;
        acc_to = it2->second;
    }

    if (acc_from->withdraw(amount, "Transfer Out to ID " + std::to_string(to_id))) {
        acc_to->deposit(amount, "Transfer In from ID " + std::to_string(from_id));
        save_database();
        return true;
    }
    return false;
}

double Bank::get_balance(int id) const {
    std::shared_ptr<Account> acc;
    {
        std::lock_guard<std::mutex> lock(bank_mtx);
        auto it = accounts.find(id);
        if(it == accounts.end()) return -1;
        acc = it->second;
    }
    return acc->get_balance();
}

void Bank::display_all_accounts() const {
    std::lock_guard<std::mutex> lock(bank_mtx);
    std::cout << "--- All Bank Accounts ---\n";
    for(const auto& pair : accounts) {
        pair.second->display_account_info();
        std::cout << "-------------------------\n";
    }
}

void Bank::display_transaction_history(int id) const {
    std::shared_ptr<Account> acc;
    {
        std::lock_guard<std::mutex> lock(bank_mtx);
        auto it = accounts.find(id);
        if(it == accounts.end()) {
            std::cout << "Account not found.\n";
            return;
        }
        acc = it->second;
    }
    acc->display_transactions();
}