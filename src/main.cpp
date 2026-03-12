#include "../include/Bank.h"
#include <iostream>
#include <limits>
#include <cctype>
#include <iomanip>

void print_main_menu() {
    std::cout << "\n=== Welcome to the Banking System ===\n";
    std::cout << "1. Create New Account\n";
    std::cout << "2. Login to Account\n";
    std::cout << "3. Exit\n";
    std::cout << "Enter your choice: ";
}

void print_account_menu(int current_account_id) {
    std::cout << "\n--- Account Dashboard (ID: " << current_account_id << ") ---\n";
    std::cout << "1. Deposit\n";
    std::cout << "2. Withdraw\n";
    std::cout << "3. Check Balance\n";
    std::cout << "4. Transfer to Another Account\n";
    std::cout << "5. View Transaction History\n";
    std::cout << "6. Logout\n";
    std::cout << "Enter your choice: ";
}

int main() {
    Bank myBank("bank_database.txt");

    while (true) {
        int choice;
        print_main_menu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 3) {
            std::cout << "Thank you for using our Banking System. Goodbye!\n";
            break;
        }

        if (choice == 1) {
            std::string name, pin;
            double balance;
            std::cout << "Enter Account Holder Name: ";
            std::getline(std::cin >> std::ws, name);
            
            while (true) {
                std::cout << "Create a 4-Digit PIN: ";
                std::cin >> pin;
                if (Account::is_valid_pin(pin)) break;
                std::cout << "Invalid format. PIN must be exactly 4 digits (e.g., 1234).\n";
            }
            
            std::cout << "Enter Initial Balance: ";
            std::cin >> balance;
            int new_id = myBank.create_account(name, pin, balance);
            std::cout << "Account creation successful! Your new Account ID is: " << new_id << "\n";
            std::cout << "Please remember this ID to login.\n";
            continue;
        }

        if (choice == 2) {
            int id;
            std::string pin;
            std::cout << "Enter Account ID: ";
            std::cin >> id;
            std::cout << "Enter PIN: ";
            std::cin >> pin;

            if (!myBank.authenticate_user(id, pin)) {
                std::cout << "Login failed. Incorrect ID or PIN.\n";
                continue;
            }

            std::cout << "\nLogin successful!\n";

            while (true) {
                int choice;
                print_account_menu(id);
                if (!(std::cin >> choice)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    continue;
                }

                if (choice == 6) {
                    std::cout << "Logging out...\n";
                    break;
                }

                switch (choice) {
                    case 1: {
                        double amount;
                        std::cout << "Enter Deposit Amount: ";
                        std::cin >> amount;
                        if(myBank.deposit(id, amount)) {
                            std::cout << "Deposit successful.\n";
                        } else {
                            std::cout << "Deposit failed.\n";
                        }
                        break;
                    }
                    case 2: {
                        double amount;
                        std::cout << "Enter Withdraw Amount: ";
                        std::cin >> amount;
                        if(myBank.withdraw(id, amount)) {
                            std::cout << "Withdrawal successful.\n";
                        } else {
                            std::cout << "Withdrawal failed (insufficient balance).\n";
                        }
                        break;
                    }
                    case 3: {
                        double bal = myBank.get_balance(id);
                        if (bal >= 0) {
                            std::cout << "Current Balance: $" << bal << "\n";
                        }
                        break;
                    }
                    case 4: {
                        int to_id;
                        double amount;
                        std::cout << "Enter Receiver Account ID: ";
                        std::cin >> to_id;
                        std::cout << "Enter Transfer Amount: ";
                        std::cin >> amount;
                        if(myBank.transfer(id, to_id, amount)) {
                            std::cout << "Transfer successful.\n";
                        } else {
                            std::cout << "Transfer failed (insufficient balance or receiver not found).\n";
                        }
                        break;
                    }
                    case 5: {
                        myBank.display_transaction_history(id);
                        break;
                    }
                    default:
                        std::cout << "Invalid choice.\n";
                }
            }
        } else {
            std::cout << "Invalid option. Please try again.\n";
        }
    }
    return 0;
}