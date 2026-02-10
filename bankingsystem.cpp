#include <iostream>
#include <string>
using namespace std;

class BankAccount {
protected:
    int accountNumber;
    string accountHolderName;
    double balance;

public:
    BankAccount(int accNo, string name, double bal) {
        accountNumber = accNo;
        accountHolderName = name;
        balance = bal;
    }

    virtual ~BankAccount() {}

    double getBalance() const {
        return balance;
    }

    virtual void deposit(double amount) {
        balance += amount;
        cout << "Amount deposited successfully.\n";
    }

    virtual void withdraw(double amount) {
        if (amount <= balance) {
            balance -= amount;
            cout << "Amount withdrawn successfully.\n";
        } else {
            cout << "Insufficient balance.\n";
        }
    }

    virtual void calculateInterest() {
    }

    virtual void displayAccountInfo() const {
        cout << "\nAccount Number: " << accountNumber
             << "\nAccount Holder: " << accountHolderName
             << "\nBalance: " << balance << endl;
    }
};

class SavingsAccount : public BankAccount {
private:
    double interestRate;

public:
    SavingsAccount(int accNo, string name, double bal, double rate)
        : BankAccount(accNo, name, bal), interestRate(rate) {}

    void calculateInterest() override {
        double interest = balance * interestRate / 100;
        balance += interest;
        cout << "Interest added: " << interest << endl;
    }
};

class CheckingAccount : public BankAccount {
private:
    double overdraftLimit;

public:
    CheckingAccount(int accNo, string name, double bal, double limit)
        : BankAccount(accNo, name, bal), overdraftLimit(limit) {}

    bool checkOverdraft(double amount) {
        return (balance - amount) >= -overdraftLimit;
    }

    void withdraw(double amount) override {
        if (checkOverdraft(amount)) {
            balance -= amount;
            cout << "Withdrawal successful.\n";
        } else {
            cout << "Overdraft limit exceeded!\n";
        }
    }
};

class FixedDepositAccount : public BankAccount {
private:
    int term; // months

public:
    FixedDepositAccount(int accNo, string name, double bal, int t)
        : BankAccount(accNo, name, bal), term(t) {}

    void calculateInterest() override {
        double interestRate = 6.5; // fixed rate
        double interest = balance * interestRate * term / (12 * 100);
        balance += interest;
        cout << "Fixed Deposit Interest added: " << interest << endl;
    }
};

int main() {
    BankAccount* account = nullptr;
    int choice;

    do {
        cout << "\n===== Banking System Menu =====\n";
        cout << "1. Create Savings Account\n";
        cout << "2. Create Checking Account\n";
        cout << "3. Create Fixed Deposit Account\n";
        cout << "4. Deposit Money\n";
        cout << "5. Withdraw Money\n";
        cout << "6. Calculate Interest\n";
        cout << "7. Display Account Info\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        int accNo, term;
        string name;
        double bal, rate, limit, amount;

        switch (choice) {
        case 1:
            cout << "Enter Account No, Name, Balance, Interest Rate: ";
            cin >> accNo >> name >> bal >> rate;
            account = new SavingsAccount(accNo, name, bal, rate);
            break;

        case 2:
            cout << "Enter Account No, Name, Balance, Overdraft Limit: ";
            cin >> accNo >> name >> bal >> limit;
            account = new CheckingAccount(accNo, name, bal, limit);
            break;

        case 3:
            cout << "Enter Account No, Name, Balance, Term (months): ";
            cin >> accNo >> name >> bal >> term;
            account = new FixedDepositAccount(accNo, name, bal, term);
            break;

        case 4:
            if (account) {
                cout << "Enter amount to deposit: ";
                cin >> amount;
                account->deposit(amount);
            } else {
                cout << "Create an account first.\n";
            }
            break;

        case 5:
            if (account) {
                cout << "Enter amount to withdraw: ";
                cin >> amount;
                account->withdraw(amount);
            } else {
                cout << "Create an account first.\n";
            }
            break;

        case 6:
            if (account) {
                account->calculateInterest(); 
            } else {
                cout << "Create an account first.\n";
            }
            break;

        case 7:
            if (account) {
                account->displayAccountInfo();
            } else {
                cout << "Create an account first.\n";
            }
            break;

        case 8:
            cout << "Thank you for using the Banking System.\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 8);

    delete account;
    return 0;
}
