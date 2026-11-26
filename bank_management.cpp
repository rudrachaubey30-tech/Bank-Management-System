// Bank Management System - C++ mini project
// Features: create/close account, deposit, withdraw, transfer,
// balance inquiry, list all, modify name, file persistence.

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

const string DATA_FILE = "accounts.txt";

class Account {
    int accNo;
    string name;
    char type;      // 'S' = Savings, 'C' = Current
    double balance;

public:
    Account() : accNo(0), type('S'), balance(0) {}
    Account(int n, string nm, char t, double b)
        : accNo(n), name(nm), type(t), balance(b) {}

    int getAccNo() const { return accNo; }
    string getName() const { return name; }
    char getType() const { return type; }
    double getBalance() const { return balance; }
    double minBalance() const { return type == 'S' ? 500 : 1000; }

    void setName(const string& n) { name = n; }
    void deposit(double amt) { balance += amt; }

    bool withdraw(double amt) {
        if (balance - amt < minBalance()) return false;
        balance -= amt;
        return true;
    }

    void display() const {
        cout << left << setw(10) << accNo
             << setw(22) << name
             << setw(10) << (type == 'S' ? "Savings" : "Current")
             << fixed << setprecision(2) << balance << "\n";
    }

    string serialize() const {
        return to_string(accNo) + "|" + name + "|" + string(1, type) + "|" +
               to_string(balance);
    }

    static Account deserialize(const string& line) {
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);
        return Account(stoi(line.substr(0, p1)),
                       line.substr(p1 + 1, p2 - p1 - 1),
                       line[p2 + 1],
                       stod(line.substr(p3 + 1)));
    }
};

class Bank {
    vector<Account> accounts;

    int findIndex(int accNo) const {
        for (size_t i = 0; i < accounts.size(); i++)
            if (accounts[i].getAccNo() == accNo) return (int)i;
        return -1;
    }

    int nextAccNo() const {
        int mx = 1000;
        for (const auto& a : accounts) mx = max(mx, a.getAccNo());
        return mx + 1;
    }

public:
    Bank() { load(); }
    ~Bank() { save(); }

    void load() {
        ifstream in(DATA_FILE);
        string line;
        while (getline(in, line))
            if (!line.empty()) accounts.push_back(Account::deserialize(line));
    }

    void save() const {
        ofstream out(DATA_FILE);
        for (const auto& a : accounts) out << a.serialize() << "\n";
    }

    void createAccount(const string& name, char type, double initial) {
        Account tmp(0, name, type, 0);
        if (initial < tmp.minBalance()) {
            cout << "Initial deposit must be at least "
                 << tmp.minBalance() << ".\n";
            return;
        }
        int no = nextAccNo();
        accounts.emplace_back(no, name, type, initial);
        save();
        cout << "Account created! Account No: " << no << "\n";
    }

    void deposit(int accNo, double amt) {
        int i = findIndex(accNo);
        if (i < 0) { cout << "Account not found.\n"; return; }
        if (amt <= 0) { cout << "Invalid amount.\n"; return; }
        accounts[i].deposit(amt);
        save();
        cout << "Deposited. New balance: " << accounts[i].getBalance() << "\n";
    }

    void withdraw(int accNo, double amt) {
        int i = findIndex(accNo);
        if (i < 0) { cout << "Account not found.\n"; return; }
        if (amt <= 0) { cout << "Invalid amount.\n"; return; }
        if (!accounts[i].withdraw(amt)) {
            cout << "Insufficient funds (minimum balance "
                 << accounts[i].minBalance() << " must remain).\n";
            return;
        }
        save();
        cout << "Withdrawn. New balance: " << accounts[i].getBalance() << "\n";
    }

    void transfer(int from, int to, double amt) {
        int i = findIndex(from), j = findIndex(to);
        if (i < 0 || j < 0) { cout << "Account not found.\n"; return; }
        if (i == j) { cout << "Cannot transfer to the same account.\n"; return; }
        if (amt <= 0) { cout << "Invalid amount.\n"; return; }
        if (!accounts[i].withdraw(amt)) {
            cout << "Insufficient funds.\n";
            return;
        }
        accounts[j].deposit(amt);
        save();
        cout << "Transfer successful.\n";
    }

    void showBalance(int accNo) const {
        int i = findIndex(accNo);
        if (i < 0) { cout << "Account not found.\n"; return; }
        header();
        accounts[i].display();
    }

    void listAll() const {
        if (accounts.empty()) { cout << "No accounts yet.\n"; return; }
        header();
        for (const auto& a : accounts) a.display();
    }

    void modifyName(int accNo, const string& name) {
        int i = findIndex(accNo);
        if (i < 0) { cout << "Account not found.\n"; return; }
        accounts[i].setName(name);
        save();
        cout << "Name updated.\n";
    }

    void closeAccount(int accNo) {
        int i = findIndex(accNo);
        if (i < 0) { cout << "Account not found.\n"; return; }
        cout << "Paying out balance of " << accounts[i].getBalance() << "\n";
        accounts.erase(accounts.begin() + i);
        save();
        cout << "Account closed.\n";
    }

private:
    static void header() {
        cout << left << setw(10) << "AccNo" << setw(22) << "Name"
             << setw(10) << "Type" << "Balance\n"
             << string(52, '-') << "\n";
    }
};

// ---------- input helpers ----------
int readInt(const string& prompt) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return x; }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a valid number.\n";
    }
}

double readDouble(const string& prompt) {
    double x;
    while (true) {
        cout << prompt;
        if (cin >> x) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return x; }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a valid amount.\n";
    }
}

string readLine(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

int main() {
    Bank bank;
    int choice;
    do {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====\n"
             << "1. Create Account\n2. Deposit\n3. Withdraw\n"
             << "4. Balance Inquiry\n5. Transfer\n6. List All Accounts\n"
             << "7. Modify Account Name\n8. Close Account\n0. Exit\n";
        choice = readInt("Choice: ");

        switch (choice) {
        case 1: {
            string name = readLine("Name: ");
            char t;
            do {
                string s = readLine("Type (S = Savings, C = Current): ");
                t = s.empty() ? ' ' : toupper(s[0]);
            } while (t != 'S' && t != 'C');
            bank.createAccount(name, t, readDouble("Initial deposit: "));
            break;
        }
        case 2: {
            int no = readInt("Account No: ");
            bank.deposit(no, readDouble("Amount: "));
            break;
        }
        case 3: {
            int no = readInt("Account No: ");
            bank.withdraw(no, readDouble("Amount: "));
            break;
        }
        case 4: bank.showBalance(readInt("Account No: ")); break;
        case 5: {
            int from = readInt("From Account No: ");
            int to = readInt("To Account No: ");
            bank.transfer(from, to, readDouble("Amount: "));
            break;
        }
        case 6: bank.listAll(); break;
        case 7: {
            int no = readInt("Account No: ");
            bank.modifyName(no, readLine("New name: "));
            break;
        }
        case 8: bank.closeAccount(readInt("Account No: ")); break;
        case 0: cout << "Goodbye!\n"; break;
        default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
