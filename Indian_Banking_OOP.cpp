// Indian Banking Transaction Analytics - OOP Demonstration in C++
#include <iostream>
#include <string>
using namespace std;

// ---------- CLASS 1: Customer (Class, Encapsulation, Constructor) ----------
class Customer {
private:                       // Encapsulation: data is hidden from outside
    string customerId;
    string name;
public:
    Customer(string id, string n) {   // Constructor: sets initial values
        customerId = id;
        name = n;
    }
    string getId() { return customerId; }     // public getters give controlled access
    string getName() { return name; }
};

// ---------- CLASS 2: Transaction ----------
class Transaction {
private:
    string txnId;
    double amount;
    string method;   // UPI / NEFT / RTGS / IMPS
    string type;     // Debit / Credit
public:
    Transaction(string id, double amt, string m, string t) {   // Constructor
        txnId = id;
        amount = amt;
        method = m;
        type = t;
    }
    void display() {
        cout << "  Txn ID: " << txnId << " | Amount: Rs." << amount
             << " | Method: " << method << " | Type: " << type << endl;
    }
};

// ---------- CLASS 3: BankAccount (Abstraction) ----------
// Abstract class: has pure virtual functions (= 0), so objects of it cannot be created.
// It only defines WHAT every account must provide; child classes decide HOW.
class BankAccount {
private:
    string accountNumber;
    double balance;          // private: can change only via deposit/withdraw
    Customer owner;          // an account belongs to a customer
public:
    BankAccount(string accNo, double bal, Customer c) : owner(c) {
        accountNumber = accNo;
        balance = bal;
    }

    virtual string getAccountType() = 0;   // pure virtual function
    virtual double getMinBalance() = 0;    // pure virtual function

    void deposit(double amount) {
        balance = balance + amount;
        cout << "  Deposited Rs." << amount << " -> Balance: Rs." << balance << endl;
    }

    bool withdraw(double amount) {
        // Uses the child's minimum balance rule (polymorphism)
        if (balance - amount >= getMinBalance()) {
            balance = balance - amount;
            cout << "  Withdrew Rs." << amount << " -> Balance: Rs." << balance << endl;
            return true;
        }
        cout << "  Withdrawal of Rs." << amount << " FAILED (minimum balance Rs."
             << getMinBalance() << " required)" << endl;
        return false;
    }

    void showAccount() {
        cout << "  Customer: " << owner.getId() << " - " << owner.getName()
             << " | Account: " << accountNumber
             << " | Type: " << getAccountType()           // calls child's version
             << " | Balance: Rs." << balance << endl;
    }
};

// ---------- CLASS 4 & 5: Child classes (Inheritance + Polymorphism) ----------
class SavingsAccount : public BankAccount {      // SavingsAccount IS-A BankAccount
public:
    SavingsAccount(string accNo, double bal, Customer c) : BankAccount(accNo, bal, c) {}
    string getAccountType() { return "Savings"; }  // overriding
    double getMinBalance() { return 1000; }
};

class CurrentAccount : public BankAccount {
public:
    CurrentAccount(string accNo, double bal, Customer c) : BankAccount(accNo, bal, c) {}
    string getAccountType() { return "Current"; }  // overriding
    double getMinBalance() { return 5000; }
};

// Polymorphism: one function works for ANY kind of account (base-class reference)
void printAccountInfo(BankAccount &acc) {
    acc.showAccount();
}

int main() {
    // Objects of Customer (constructor called)
    Customer c1("C101", "Rahul Sharma");
    Customer c2("C102", "Priya Mehta");

    // Objects of child classes
    SavingsAccount acc1("SB1001", 15000, c1);
    CurrentAccount acc2("CA2001", 20000, c2);

    cout << "=== Account Details (Polymorphism) ===" << endl;
    printAccountInfo(acc1);
    printAccountInfo(acc2);

    cout << "\n=== Operations on Savings Account ===" << endl;
    acc1.deposit(5000);
    acc1.withdraw(2500);
    acc1.withdraw(20000);   // fails: balance would fall below Rs.1000

    cout << "\n=== Operations on Current Account ===" << endl;
    acc2.withdraw(12000);   // allowed, balance stays >= 5000
    acc2.withdraw(5000);    // fails: balance would fall below Rs.5000

    cout << "\n=== Transaction Details ===" << endl;
    Transaction t1("TXN1001", 5000, "NEFT", "Credit");
    Transaction t2("TXN1002", 2500, "UPI", "Debit");
    Transaction t3("TXN1003", 12000, "RTGS", "Debit");
    t1.display();
    t2.display();
    t3.display();

    return 0;
}
