#include "../include/Bank.h"
#include <iostream>
#include <limits>

void print_menu() {
    std::cout << "\n=== Banking System Menu ===\n";
    std::cout << "1. Create Account\n";
    std::cout << "2. Deposit\n";
    std::cout << "3. Withdraw\n";
    std::cout << "4. Check Balance\n";
    std::cout << "5. Display All Accounts\n";
    std::cout << "6. Transfer Between Accounts\n";
    std::cout << "7. View Transaction History\n";
    std::cout << "8. Exit\n";
    std::cout << "Enter your choice: ";
}

int main() {
    // The Bank object automatically loads existing accounts from 'bank_database.txt' 
    // when it is created, and saves them automatically whenever modified.
    Bank myBank("bank_database.txt");
    int choice;

    while (true) {
        print_menu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 8) {
            std::cout << "Exiting...\n";
            // Destructor of myBank saves the database one last time automatically
            break;
        }

        switch (choice) {
            case 1: {
                std::string name, pin;
                double balance;
                std::cout << "Enter Account Holder Name: ";
                std::cin >> name;
                std::cout << "Create a 4-Digit PIN: ";
                std::cin >> pin;
                std::cout << "Enter Initial Balance: ";
                std::cin >> balance;
                int new_id = myBank.create_account(name, pin, balance);
                std::cout << "Account creation completed. Your new Account ID is: " << new_id << "\n";
                break;
            }
            case 2: {
                int id;
                double amount;
                std::cout << "Enter Account ID: ";
                std::cin >> id;
                std::cout << "Enter Deposit Amount: ";
                std::cin >> amount;
                if(myBank.deposit(id, amount)) {
                    std::cout << "Deposit successful.\n";
                } else {
                    std::cout << "Account not found.\n";
                }
                break;
            }
            case 3: {
                int id;
                std::string pin;
                double amount;
                std::cout << "Enter Account ID: ";
                std::cin >> id;
                std::cout << "Enter PIN: ";
                std::cin >> pin;
                if (!myBank.authenticate_user(id, pin)) {
                    std::cout << "Authentication failed or account not found.\n";
                    break;
                }
                std::cout << "Enter Withdraw Amount: ";
                std::cin >> amount;
                if(myBank.withdraw(id, amount)) {
                    std::cout << "Withdrawal successful.\n";
                } else {
                    std::cout << "Withdrawal failed (insufficient balance).\n";
                }
                break;
            }
            case 4: {
                int id;
                std::string pin;
                std::cout << "Enter Account ID: ";
                std::cin >> id;
                std::cout << "Enter PIN: ";
                std::cin >> pin;
                if (!myBank.authenticate_user(id, pin)) {
                    std::cout << "Authentication failed or account not found.\n";
                    break;
                }
                double bal = myBank.get_balance(id);
                if (bal >= 0) {
                    std::cout << "Current Balance: $" << bal << "\n";
                }
                break;
            }
            case 5: {
                myBank.display_all_accounts();
                break;
            }
            case 6: {
                int from_id, to_id;
                std::string pin;
                double amount;
                std::cout << "Enter Sender Account ID: ";
                std::cin >> from_id;
                std::cout << "Enter Sender PIN: ";
                std::cin >> pin;
                if (!myBank.authenticate_user(from_id, pin)) {
                    std::cout << "Authentication failed or sender account not found.\n";
                    break;
                }
                std::cout << "Enter Receiver Account ID: ";
                std::cin >> to_id;
                std::cout << "Enter Transfer Amount: ";
                std::cin >> amount;
                if(myBank.transfer(from_id, to_id, amount)) {
                    std::cout << "Transfer successful.\n";
                } else {
                    std::cout << "Transfer failed (insufficient balance or receiver not found).\n";
                }
                break;
            }
            case 7: {
                int id;
                std::string pin;
                std::cout << "Enter Account ID: ";
                std::cin >> id;
                std::cout << "Enter PIN: ";
                std::cin >> pin;
                if (!myBank.authenticate_user(id, pin)) {
                    std::cout << "Authentication failed or account not found.\n";
                    break;
                }
                myBank.display_transaction_history(id);
                break;
            }
            default:
                std::cout << "Invalid choice.\n";
        }
    }
    return 0;
}