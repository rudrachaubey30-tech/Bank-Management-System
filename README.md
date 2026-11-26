# Bank Management System (C++)

A console-based bank management system built in C++ using object-oriented programming and file handling.

## Features
- Create and close accounts (Savings / Current)
- Deposit, withdraw, and transfer money
- Balance inquiry and list of all accounts
- Modify account holder name
- Minimum balance rules (Savings: 500, Current: 1000)
- Data persisted in `accounts.txt` between runs

## Concepts Used
- Classes and objects, encapsulation
- Constructors and destructors
- STL `vector`
- File handling with `fstream`
- Input validation

## How to Run
```bash
g++ -std=c++17 bank_management.cpp -o bank
./bank
```
On Windows: `g++ -std=c++17 bank_management.cpp -o bank.exe` then `bank.exe`

## Sample Menu
```
===== BANK MANAGEMENT SYSTEM =====
1. Create Account
2. Deposit
3. Withdraw
4. Balance Inquiry
5. Transfer
6. List All Accounts
7. Modify Account Name
8. Close Account
0. Exit
```

## Future Improvements
- PIN-based login
- Transaction history
- Inheritance (SavingsAccount / CurrentAccount) with interest calculation
- Exception handling

## Author
Rudra — [GitHub](https://github.com/rudrachaubey30-tech)
