# Bank Management Application in C++

## Objective

To design and implement a C++ based Bank Management Application that simulates core banking operations using object-oriented programming and file handling.

---

# Features

* Create bank account
* Deposit money
* Withdraw money
* Check account balance
* Display customer details
* File handling for permanent storage
* Menu-driven banking operations
* Object-Oriented Programming concepts used

---

# Concepts Used

* Classes and Objects
* Encapsulation
* File Handling
* Functions
* Menu-Driven Programming

---

# C++ Program Code

```cpp
#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class BankAccount
{
private:
    int accountNumber;
    char name[50];
    float balance;

public:
    void createAccount()
    {
        cout << "Enter Account Number: ";
        cin >> accountNumber;

        cin.ignore();

        cout << "Enter Customer Name: ";
        cin.getline(name, 50);

        cout << "Enter Initial Balance: ";
        cin >> balance;
    }

    void displayAccount()
    {
        cout << "\nAccount Number : " << accountNumber;
        cout << "\nCustomer Name  : " << name;
        cout << "\nBalance        : " << balance << endl;
    }

    int getAccountNumber()
    {
        return accountNumber;
    }

    float getBalance()
    {
        return balance;
    }

    void deposit()
    {
        float amount;

        cout << "Enter Amount to Deposit: ";
        cin >> amount;

        balance += amount;

        cout << "\nAmount Deposited Successfully!\n";
    }

    void withdraw()
    {
        float amount;

        cout << "Enter Amount to Withdraw: ";
        cin >> amount;

        if (amount > balance)
        {
            cout << "\nInsufficient Balance!\n";
        }
        else
        {
            balance -= amount;
            cout << "\nWithdrawal Successful!\n";
        }
    }
};

// Function to create account
void createNewAccount()
{
    BankAccount acc;

    ofstream file("bank.dat", ios::binary | ios::app);

    acc.createAccount();

    file.write((char*)&acc, sizeof(acc));

    file.close();

    cout << "\nAccount Created Successfully!\n";
}

// Function to display all accounts
void displayAllAccounts()
{
    BankAccount acc;

    ifstream file("bank.dat", ios::binary);

    if (!file)
    {
        cout << "\nNo Records Found!\n";
        return;
    }

    cout << "\n===== Customer Records =====\n";

    while (file.read((char*)&acc, sizeof(acc)))
    {
        acc.displayAccount();
        cout << "-----------------------------\n";
    }

    file.close();
}

// Function to search account
void searchAccount()
{
    BankAccount acc;
    int accNo;
    bool found = false;

    ifstream file("bank.dat", ios::binary);

    cout << "Enter Account Number to Search: ";
    cin >> accNo;

    while (file.read((char*)&acc, sizeof(acc)))
    {
        if (acc.getAccountNumber() == accNo)
        {
            cout << "\nAccount Found:\n";
            acc.displayAccount();
            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "\nAccount Not Found!\n";
    }

    file.close();
}

// Function for deposit
void depositAmount()
{
    BankAccount acc;
    int accNo;
    bool found = false;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    cout << "Enter Account Number: ";
    cin >> accNo;

    while (file.read((char*)&acc, sizeof(acc)))
    {
        if (acc.getAccountNumber() == accNo)
        {
            acc.deposit();

            int pos = (-1) * sizeof(acc);
            file.seekp(pos, ios::cur);

            file.write((char*)&acc, sizeof(acc));

            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "\nAccount Not Found!\n";
    }

    file.close();
}

// Function for withdrawal
void withdrawAmount()
{
    BankAccount acc;
    int accNo;
    bool found = false;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    cout << "Enter Account Number: ";
    cin >> accNo;

    while (file.read((char*)&acc, sizeof(acc)))
    {
        if (acc.getAccountNumber() == accNo)
        {
            acc.withdraw();

            int pos = (-1) * sizeof(acc);
            file.seekp(pos, ios::cur);

            file.write((char*)&acc, sizeof(acc));

            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "\nAccount Not Found!\n";
    }

    file.close();
}

// Function to check balance
void checkBalance()
{
    BankAccount acc;
    int accNo;
    bool found = false;

    ifstream file("bank.dat", ios::binary);

    cout << "Enter Account Number: ";
    cin >> accNo;

    while (file.read((char*)&acc, sizeof(acc)))
    {
        if (acc.getAccountNumber() == accNo)
        {
            cout << "\nCurrent Balance: " << acc.getBalance() << endl;
            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "\nAccount Not Found!\n";
    }

    file.close();
}

// Main Function
int main()
{
    int choice;

    do
    {
        cout << "\n========== Bank Management System ==========";
        cout << "\n1. Create Account";
        cout << "\n2. Display All Accounts";
        cout << "\n3. Search Account";
        cout << "\n4. Deposit Money";
        cout << "\n5. Withdraw Money";
        cout << "\n6. Check Balance";
        cout << "\n7. Exit";
        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            createNewAccount();
            break;

        case 2:
            displayAllAccounts();
            break;

        case 3:
            searchAccount();
            break;

        case 4:
            depositAmount();
            break;

        case 5:
            withdrawAmount();
            break;

        case 6:
            checkBalance();
            break;

        case 7:
            cout << "\nThank You for Using Bank Management System!\n";
            break;

        default:
            cout << "\nInvalid Choice! Please Try Again.\n";
        }

    } while (choice != 7);

    return 0;
}
```

---

# Explanation

## 1. Class Used

The program uses a `BankAccount` class containing:

* Account Number
* Customer Name
* Account Balance

## 2. Object-Oriented Programming

The application uses:

* Encapsulation
* Objects and Classes
* Member Functions

## 3. File Handling

Customer records are stored permanently in:
`bank.dat`

This ensures data remains available even after closing the application.

## 4. Banking Operations

The system supports:

1. Create Account
2. Deposit Money
3. Withdraw Money
4. Balance Inquiry
5. Search Account
6. Display All Accounts

---

# Sample Output

```text
========== Bank Management System ==========
1. Create Account
2. Display All Accounts
3. Search Account
4. Deposit Money
5. Withdraw Money
6. Check Balance
7. Exit
Enter Your Choice: 1

Enter Account Number: 1001
Enter Customer Name: Ravi
Enter Initial Balance: 5000

Account Created Successfully!
```

---

# Advantages

* Secure record management
* Easy banking operations
* Persistent data storage
* User-friendly menu system
* Efficient deposit and withdrawal handling

---

# Conclusion

The Bank Management Application in C++ successfully performs essential banking operations such as account creation, deposit, withdrawal, and balance inquiry using object-oriented programming and file handling. The application securely stores customer records and provides a reliable banking management solution.
