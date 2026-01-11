#include <iostream>
#include <string>
using namespace std;

class BankAccount {
private:
    string name;
    double balance;

public:
    BankAccount(string accountName, double initialBalance) {
        name = accountName;
        cout << "Constructor called for " << name << endl;

        if (initialBalance < 0) {
            throw "Error: Cannot create account with negative balance!";
        }

        balance = initialBalance;
        cout << "Account created for " << name << " with balance: $" << balance << endl;
    }

    ~BankAccount() {
        cout << "Destructor called for " << name << ". Final balance: $" << balance << endl;
    }
    
    void withdraw(double amount) {
        cout << name << " trying to withdraw: $" << amount << endl;

        if (amount > balance) {
            throw "Error: Insufficient funds!";
        }

        balance -= amount;
        cout << "Withdrawal successful. New balance: $" << balance << endl;
    }

    void showBalance() {
        cout << name << "'s current balance: $" << balance << endl;
    }
};

int main() {
    cout << "=== Test 1: Valid Account ===" << endl;
    BankAccount* acc1 = NULL;
    try {
        acc1 = new BankAccount("Wasif", 1000);
        acc1->withdraw(200);
        acc1->showBalance();
        delete acc1;
        cout << "Account deleted successfully\n" << endl;
    }
    catch (const char* error) {
        cout << error << endl;
        if (acc1 != NULL) {
            delete acc1;
        }
    }


    cout << "=== Test 2: Negative Balance ===" << endl;
    BankAccount* acc2 = NULL;
    try {
        acc2 = new BankAccount("Ahmed", -500);  
        delete acc2;
    }
    catch (const char* error) {
        cout << error << endl;
        cout << "Account was not created (no destructor call)\n" << endl;
    }


    cout << "=== Test 3: Withdraw Too Much ===" << endl;
    BankAccount* acc3 = NULL;
    try {
        acc3 = new BankAccount("Danial", 500);
        acc3->withdraw(100);   
        acc3->withdraw(600);  
        delete acc3;
    }
    catch (const char* error) {
        cout << error << endl;
        if (acc3 != NULL) {
            delete acc3;
            cout << "Account cleaned up after error\n" << endl;
        }
    }

    cout << "Program ended successfully!" << endl;
    return 0;
}