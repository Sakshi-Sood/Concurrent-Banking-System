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
                int id;
                std::string name;
                double balance;
                std::cout << "Enter Account ID: ";
                std::cin >> id;
                std::cout << "Enter Account Holder Name: ";
                std::cin >> name;
                std::cout << "Enter Initial Balance: ";
                std::cin >> balance;
                myBank.create_account(id, name, balance);
                std::cout << "Account creation completed.\n";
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
                double amount;
                std::cout << "Enter Account ID: ";
                std::cin >> id;
                std::cout << "Enter Withdraw Amount: ";
                std::cin >> amount;
                if(myBank.withdraw(id, amount)) {
                    std::cout << "Withdrawal successful.\n";
                } else {
                    std::cout << "Withdrawal failed (insufficient balance or account not found).\n";
                }
                break;
            }
            case 4: {
                int id;
                std::cout << "Enter Account ID: ";
                std::cin >> id;
                double bal = myBank.get_balance(id);
                if (bal >= 0) {
                    std::cout << "Current Balance: $" << bal << "\n";
                } else {
                    std::cout << "Account not found.\n";
                }
                break;
            }
            case 5: {
                myBank.display_all_accounts();
                break;
            }
            case 6: {
                int from_id, to_id;
                double amount;
                std::cout << "Enter Sender Account ID: ";
                std::cin >> from_id;
                std::cout << "Enter Receiver Account ID: ";
                std::cin >> to_id;
                std::cout << "Enter Transfer Amount: ";
                std::cin >> amount;
                if(myBank.transfer(from_id, to_id, amount)) {
                    std::cout << "Transfer successful.\n";
                } else {
                    std::cout << "Transfer failed (insufficient balance or accounts not found).\n";
                }
                break;
            }
            case 7: {
                int id;
                std::cout << "Enter Account ID: ";
                std::cin >> id;
                myBank.display_transaction_history(id);
                break;
            }
            default:
                std::cout << "Invalid choice.\n";
        }
    }
    return 0;
}