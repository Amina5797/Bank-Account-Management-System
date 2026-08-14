#include <iostream>
#include <fstream>
using namespace std;

const int MAX = 1000;

int accountNumber[MAX];
string accountName[MAX];
float balance[MAX];

int totalAccounts = 0;


void saveToFile() {
    ofstream file("D:\\PF project\\accounts.txt");

    for (int i = 0; i < totalAccounts; i++) {
        file << accountNumber[i] << endl;
        file << accountName[i] << endl;
        file << balance[i] << endl;
    }

    file.close();
}

void loadFromFile() {
    ifstream file("D:\\PF project\\accounts.txt");
    totalAccounts = 0;

    while (file >> accountNumber[totalAccounts]) {
        file.ignore();
        getline(file, accountName[totalAccounts]);
        file >> balance[totalAccounts];
        totalAccounts++;
    }

    file.close();
}



void createAccount() {
    if (totalAccounts >= MAX) {
        cout << "Account limit reached!" << endl;
        return;
    }

    cout << "Enter Account Number: ";
    cin >> accountNumber[totalAccounts];

    cout << "Enter Account Holder Name: ";
    cin.ignore();
    getline(cin, accountName[totalAccounts]);

    cout << "Enter Initial Balance: ";
    cin >> balance[totalAccounts];

    totalAccounts++;
    saveToFile();

    cout << "Account created successfully!" << endl;
}

void viewAccounts() {
    if (totalAccounts == 0) {
        cout << "\nNo accounts available." << endl;
        return;
    }

    for (int i = 0; i < totalAccounts; i++) {
        cout << "\nAccount Number: " << accountNumber[i];
        cout << "\nName: " << accountName[i];
        cout << "\nBalance: " << balance[i] << endl;
    }
}

void depositMoney() {
    int acc;
    float amount;
    cout << "\nEnter Account Number: ";
    cin >> acc;

    for (int i = 0; i < totalAccounts; i++) {
        if (accountNumber[i] == acc) {
            cout << "Enter Amount to Deposit: ";
            cin >> amount;
            balance[i] += amount;
            saveToFile(); 
            cout << "Amount deposited successfully!" << endl;
            return;
        }
    }

    cout << "Account not found!" << endl;
}

void withdrawMoney() {
    int acc;
    float amount;
    cout << "\nEnter Account Number: ";
    cin >> acc;

    for (int i = 0; i < totalAccounts; i++) {
        if (accountNumber[i] == acc) {
            cout << "Enter Amount to Withdraw: ";
            cin >> amount;

            if (amount <= balance[i]) {
                balance[i] -= amount;
                saveToFile(); 
                cout << "Withdrawal successful!" << endl;
            } else {
                cout << "Insufficient balance!" << endl;
            }
            return;
        }
    }

    cout << "Account not found!" << endl;
}

void checkBalance() {
    int acc;
    cout << "\nEnter Account Number: ";
    cin >> acc;

    for (int i = 0; i < totalAccounts; i++) {
        if (accountNumber[i] == acc) {
            cout << "Current Balance: " << balance[i] << endl;
            return;
        }
    }

    cout << "Account not found!" << endl;
}

int main() {
    int choice;
    loadFromFile(); 

    do {
        cout << "\n===== BANK ACCOUNT MANAGEMENT SYSTEM =====";
        cout << "\n1. Create Account";
        cout << "\n2. View Accounts";
        cout << "\n3. Deposit Money";
        cout << "\n4. Withdraw Money";
        cout << "\n5. Check Balance";
        cout << "\n6. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: createAccount(); break;
            case 2: viewAccounts(); break;
            case 3: depositMoney(); break;
            case 4: withdrawMoney(); break;
            case 5: checkBalance(); break;
            case 6: cout << "Thank you for using the system!" << endl; break;
            default: cout << "Invalid choice!" << endl;
        }
    } while (choice != 6);

    return 0;
}


