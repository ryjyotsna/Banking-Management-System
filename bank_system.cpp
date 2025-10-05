#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;

//Class representing a Bank Account
class Account {
private:
    // Private data members (cannot be accessed directly)
    string name;
    string email;
    string password;
    string mobileNumber;
    long long int accountNumber;
    double balance;

public:
    //Default constructor
    Account() {}

    // ✅ Parameterized constructor
    Account(string n, string e, string p, string m, long long int accNum) {
        name = n;
        email = e;
        password = p;
        mobileNumber = m;
        accountNumber = accNum;
        balance = 0.0;
    }

    //Function to return account number
    long long int getAccountNumber() const {
        return accountNumber;
    }

    //verify email and password
    bool verifyLogin(string e, string p) const {
        return (email == e && password == p);
    }

    // ✅deposit amount
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Amount deposited successfully.\n";
        } else {
            cout << "Invalid deposit amount.\n";
        }
    }

    //Function to withdraw amount
    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "Invalid withdrawal amount.\n";
        } else if (amount > balance) {
            cout << "Insufficient balance.\n";
        } else {
            balance -= amount;
            cout << "Amount withdrawn successfully.\n";
        }
    }

    //Function to check balance
    void checkBalance() const {
        cout << "Your current balance is: " << balance << endl;
    }

    //Function to display account details
    void displayDetails() const {
        cout << "\n------ Account Details ------\n";
        cout << "Name: " << name << endl;
        cout << "Email: " << email << endl;
        cout << "Mobile Number: " << mobileNumber << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Balance: " << balance << endl;
        cout << "-----------------------------\n";
    }
};

//Function to generate account number random
long long int generateAccountNumber() {
    long long int num = 10000000000 + rand() % 90000000000;
    return num;
}

//Function to create a new account
void createNewAccount(vector<Account> &accounts) {
    string name, email, password, mobileNumber;

    cout << "Enter your name: ";
    cin.ignore();
    getline(cin, name);

    cout << "Enter your email: ";
    getline(cin, email);

    cout << "Set your password: ";
    getline(cin, password);

    cout << "Enter your mobile number: ";
    getline(cin, mobileNumber);

    long long int accNum = generateAccountNumber();

    // Create a new Account object and add it to the list
    Account newAcc(name, email, password, mobileNumber, accNum);
    accounts.push_back(newAcc);

    cout << "Account created successfully! Your account number is: " << accNum << endl;
}

//Function to delete an account
void deleteAccount(vector<Account> &accounts) {
    string email, password;
    cout << "Enter your email: ";
    cin.ignore();
    getline(cin, email);
    cout << "Enter your password: ";
    getline(cin, password);

    bool found = false;
    for (size_t i = 0; i < accounts.size(); i++) {
        if (accounts[i].verifyLogin(email, password)) {
            accounts.erase(accounts.begin() + i);
            cout << "Account deleted successfully.\n";
            found = true;
            break;
        }
    }

    if (!found)
        cout << "No account found with this email/password.\n";
}

// deposit amount
void depositAmount(vector<Account> &accounts) {
    string email, password;
    cout << "Enter your email: ";
    cin.ignore();
    getline(cin, email);
    cout << "Enter your password: ";
    getline(cin, password);

    bool found = false;
    for (auto &acc : accounts) {
        if (acc.verifyLogin(email, password)) {
            double amount;
            cout << "Enter amount to deposit: ";
            cin >> amount;
            acc.deposit(amount);
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Login failed! Account not found.\n";
}

// Function to check balance
void balanceEnquiry(vector<Account> &accounts) {
    string email, password;
    cout << "Enter your email: ";
    cin.ignore();
    getline(cin, email);
    cout << "Enter your password: ";
    getline(cin, password);

    bool found = false;
    for (const auto &acc : accounts) {
        if (acc.verifyLogin(email, password)) {
            acc.checkBalance();
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Invalid email or password.\n";
}

//Function to withdraw amount
void withdrawAmount(vector<Account> &accounts) {
    string email, password;
    cout << "Enter your email: ";
    cin.ignore();
    getline(cin, email);
    cout << "Enter your password: ";
    getline(cin, password);

    bool found = false;
    for (auto &acc : accounts) {
        if (acc.verifyLogin(email, password)) {
            double amount;
            cout << "Enter amount to withdraw: ";
            cin >> amount;
            acc.withdraw(amount);
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Invalid email or password.\n";
}

//Function to display account details
void accountDetails(vector<Account> &accounts) {
    string email, password;
    cout << "Enter your email: ";
    cin.ignore();
    getline(cin, email);
    cout << "Enter your password: ";
    getline(cin, password);

    bool found = false;
    for (const auto &acc : accounts) {
        if (acc.verifyLogin(email, password)) {
            acc.displayDetails();
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Invalid login details.\n";
}

//Main Function
int main() {
    srand(time(0));
    vector<Account> accounts;
    int choice;

    do {
        cout << "\n==== Banking System Menu ====\n";
        cout << "1. Create New Account\n";
        cout << "2. Delete Account\n";
        cout << "3. Deposit Amount\n";
        cout << "4. Balance Enquiry\n";
        cout << "5. Withdraw Amount\n";
        cout << "6. My Account Details\n";
        cout << "7. Exit\n";
        cout << "Enter your choice (1-7): ";
        cin >> choice;

        switch (choice) {
        case 1:
            createNewAccount(accounts);
            break;
        case 2:
            deleteAccount(accounts);
            break;
        case 3:
            depositAmount(accounts);
            break;
        case 4:
            balanceEnquiry(accounts);
            break;
        case 5:
            withdrawAmount(accounts);
            break;
        case 6:
            accountDetails(accounts);
            break;
        case 7:
            cout << "Thank you for using the Banking System. Goodbye!\n";
            break;
        default:
            cout << "Invalid choice! Please enter a number between 1 and 7.\n";
        }
    } while (choice != 7);

    return 0;
}
