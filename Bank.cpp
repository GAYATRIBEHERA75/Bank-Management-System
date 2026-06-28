#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

class Account {
public:
int accNo;
string name;
int pin;
double balance;


void display() {
    cout << "\nAccount Number : " << accNo;
    cout << "\nName           : " << name;
    cout << "\nBalance        : Rs." << balance << endl;
}


};

vector<Account> accounts;

// Save accounts to file
void saveAccounts() {
ofstream file("accounts.txt");


for (Account acc : accounts) {
    file << acc.accNo << ","
         << acc.name << ","
         << acc.pin << ","
         << acc.balance << endl;
}

file.close();


}

// Load accounts from file
void loadAccounts() {
ifstream file("accounts.txt");


if (!file)
    return;

string line;

while (getline(file, line)) {
    stringstream ss(line);
    string temp;
    Account acc;

    getline(ss, temp, ',');
    acc.accNo = stoi(temp);

    getline(ss, acc.name, ',');

    getline(ss, temp, ',');
    acc.pin = stoi(temp);

    getline(ss, temp);
    acc.balance = stod(temp);

    accounts.push_back(acc);
}

file.close();


}

// Transaction logger
void logTransaction(string message) {
ofstream file("transactions.txt", ios::app);


file << message << endl;

file.close();


}

// Create Account
void createAccount() {
Account a;


cout << "\nEnter Account Number: ";
cin >> a.accNo;

for (Account acc : accounts) {
    if (acc.accNo == a.accNo) {
        cout << "\nAccount Number already exists!\n";
        return;
    }
}

cin.ignore();

cout << "Enter Name: ";
getline(cin, a.name);

cout << "Create 4-digit PIN: ";
cin >> a.pin;

cout << "Enter Initial Balance: ";
cin >> a.balance;

if (a.balance < 0) {
    cout << "\nBalance cannot be negative!\n";
    return;
}

accounts.push_back(a);
saveAccounts();

logTransaction(
    "New account created: " +
    to_string(a.accNo)
);

cout << "\nAccount Created Successfully!\n";


}

// Display Accounts
void displayAccounts() {
if (accounts.empty()) {
cout << "\nNo accounts available.\n";
return;
}


cout << "\n========== ACCOUNT DETAILS ==========\n";

for (Account acc : accounts) {
    acc.display();
    cout << "-----------------------------------\n";
}


}

// Search Account
void searchAccount() {
int accNo;


cout << "\nEnter Account Number: ";
cin >> accNo;

for (Account acc : accounts) {
    if (acc.accNo == accNo) {
        cout << "\nAccount Found!\n";
        acc.display();
        return;
    }
}

cout << "\nAccount Not Found!\n";


}

// Deposit Money
void depositMoney() {
int accNo;
double amount;


cout << "\nEnter Account Number: ";
cin >> accNo;

for (int i = 0; i < accounts.size(); i++) {
    if (accounts[i].accNo == accNo) {
        cout << "Enter Amount: ";
        cin >> amount;

        if (amount <= 0) {
            cout << "\nInvalid Amount!\n";
            return;
        }

        accounts[i].balance += amount;

        saveAccounts();

        logTransaction(
            "Account " +
            to_string(accNo) +
            " deposited Rs." +
            to_string((int)amount)
        );

        cout << "\nDeposit Successful!\n";
        return;
    }
}

cout << "\nAccount Not Found!\n";


}

// Withdraw Money
void withdrawMoney() {
int accNo;
double amount;


cout << "\nEnter Account Number: ";
cin >> accNo;

for (int i = 0; i < accounts.size(); i++) {
    if (accounts[i].accNo == accNo) {
        cout << "Enter Amount: ";
        cin >> amount;

        if (amount <= 0) {
            cout << "\nInvalid Amount!\n";
            return;
        }

        if (amount > accounts[i].balance) {
            cout << "\nInsufficient Balance!\n";
            return;
        }

        accounts[i].balance -= amount;

        saveAccounts();

        logTransaction(
            "Account " +
            to_string(accNo) +
            " withdrew Rs." +
            to_string((int)amount)
        );

        cout << "\nWithdrawal Successful!\n";
        return;
    }
}

cout << "\nAccount Not Found!\n";


}

// Delete Account
void deleteAccount() {
int accNo;


cout << "\nEnter Account Number: ";
cin >> accNo;

for (int i = 0; i < accounts.size(); i++) {
    if (accounts[i].accNo == accNo) {
        accounts.erase(accounts.begin() + i);

        saveAccounts();

        logTransaction(
            "Account deleted: " +
            to_string(accNo)
        );

        cout << "\nAccount Deleted Successfully!\n";
        return;
    }
}

cout << "\nAccount Not Found!\n";


}

// Transfer Money
void transferMoney() {
int sender, receiver;
double amount;


cout << "\nEnter Sender Account Number: ";
cin >> sender;

cout << "Enter Receiver Account Number: ";
cin >> receiver;

cout << "Enter Amount: ";
cin >> amount;

int s = -1;
int r = -1;

for (int i = 0; i < accounts.size(); i++) {
    if (accounts[i].accNo == sender)
        s = i;

    if (accounts[i].accNo == receiver)
        r = i;
}

if (s == -1 || r == -1) {
    cout << "\nOne or both accounts not found!\n";
    return;
}

if (amount <= 0) {
    cout << "\nInvalid Amount!\n";
    return;
}

if (accounts[s].balance < amount) {
    cout << "\nInsufficient Balance!\n";
    return;
}

accounts[s].balance -= amount;
accounts[r].balance += amount;

saveAccounts();

logTransaction(
    "Account " +
    to_string(sender) +
    " transferred Rs." +
    to_string((int)amount) +
    " to Account " +
    to_string(receiver)
);

cout << "\nTransfer Successful!\n";


}

// Login
void login() {
int accNo, pin;


cout << "\nEnter Account Number: ";
cin >> accNo;

cout << "Enter PIN: ";
cin >> pin;

for (Account acc : accounts) {
    if (acc.accNo == accNo &&
        acc.pin == pin) {

        cout << "\nLogin Successful!\n";
        cout << "Welcome, "
             << acc.name
             << "!\n";
        return;
    }
}

cout << "\nInvalid Account Number or PIN!\n";


}

// Total Bank Funds
void totalFunds() {
double total = 0;


for (Account acc : accounts) {
    total += acc.balance;
}

cout << "\nTotal Bank Funds: Rs."
     << total << endl;


}

// Main Function
int main() {
loadAccounts();


int choice;

do {
    cout << "\n=====================================\n";
    cout << "      BANK MANAGEMENT SYSTEM\n";
    cout << "=====================================\n";
    cout << "1. Create Account\n";
    cout << "2. Display Accounts\n";
    cout << "3. Search Account\n";
    cout << "4. Deposit Money\n";
    cout << "5. Withdraw Money\n";
    cout << "6. Delete Account\n";
    cout << "7. Transfer Money\n";
    cout << "8. Login\n";
    cout << "9. Total Bank Funds\n";
    cout << "10. Exit\n";

    cout << "\nEnter Your Choice: ";
    cin >> choice;

    switch (choice) {
    case 1:
        createAccount();
        break;

    case 2:
        displayAccounts();
        break;

    case 3:
        searchAccount();
        break;

    case 4:
        depositMoney();
        break;

    case 5:
        withdrawMoney();
        break;

    case 6:
        deleteAccount();
        break;

    case 7:
        transferMoney();
        break;

    case 8:
        login();
        break;

    case 9:
        totalFunds();
        break;

    case 10:
        cout << "\nThank You for Using Bank Management System!\n";
        break;

    default:
        cout << "\nInvalid Choice!\n";
    }

} while (choice != 10);

return 0;


}
