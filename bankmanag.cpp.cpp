#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>
#include <memory>
#include <fstream>
#include <sstream>
#include <cmath>

using namespace std;

// ---------- PART 10: INPUT VALIDATION HELPERS ----------
bool readIntegerInput(int& value)
{
    if (cin >> value)
        return true;

    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid input. Please enter a whole number.\n";
    return false;
}

bool readDoubleInput(double& value)
{
    if (cin >> value && isfinite(value))
        return true;

    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid input. Please enter a valid number.\n";
    return false;
}

// =====================================================
// PART 1: CUSTOMER CLASS
// =====================================================
class Customer
{
private:
    int customerID;
    string name;
    string address;
    string phone;
    string email;

public:
    Customer(int id, string n, string a, string p, string e)
        : customerID(id), name(n), address(a), phone(p), email(e) {}

    int getCustomerID() const
    {
        return customerID;
    }

    string getName() const { return name; }
    string getAddress() const { return address; }
    string getPhone() const { return phone; }
    string getEmail() const { return email; }

    void displayCustomer() const
    {
        cout << "\nCustomer ID : " << customerID;
        cout << "\nName        : " << name;
        cout << "\nAddress     : " << address;
        cout << "\nPhone       : " << phone;
        cout << "\nEmail       : " << email << endl;
    }

    void updateCustomer()
    {
        cout << "\nEnter New Name: ";
        getline(cin, name);

        cout << "Enter New Address: ";
        getline(cin, address);

        cout << "Enter New Phone: ";
        getline(cin, phone);

        cout << "Enter New Email: ";
        getline(cin, email);

        cout << "\nCustomer details updated successfully!\n";
    }
};

// =====================================================
// PART 2: BASE ACCOUNT CLASS
// =====================================================
class Account
{
private:
    int accountNumber;
    int customerID;
    double balance;
    string accountType;
    string accountStatus;

public:
    Account(int accNo, int custID, double bal,
            string type, string status)
        : accountNumber(accNo), customerID(custID), balance(bal),
          accountType(type), accountStatus(status) {}

    virtual ~Account() = default;

    int getAccountNumber() const { return accountNumber; }
    int getCustomerID() const { return customerID; }
    double getBalance() const { return balance; }
    string getAccountType() const { return accountType; }
    string getAccountStatus() const { return accountStatus; }

    void setAccountStatus(const string& status)
    {
        accountStatus = status;
    }

    void displayAccount() const
    {
        cout << "\nAccount Number : " << accountNumber;
        cout << "\nCustomer ID    : " << customerID;
        cout << "\nAccount Type   : " << accountType;
        cout << "\nBalance        : NPR "
             << fixed << setprecision(2) << balance;
        cout << "\nStatus         : " << accountStatus << endl;
    }

    virtual void displayAccountDetails() const
    {
        displayAccount();
    }

    bool deposit(double amount)
    {
        if (accountStatus != "Active" || amount <= 0)
            return false;

        balance += amount;
        return true;
    }

protected:
    // Shared withdrawal logic. A derived account can supply an allowed limit.
    bool withdrawWithinLimit(double amount, double allowedLimit)
    {
        if (accountStatus != "Active" || amount <= 0 ||
            amount > balance + allowedLimit)
            return false;

        balance -= amount;
        return true;
    }

public:
    virtual bool withdraw(double amount)
    {
        return withdrawWithinLimit(amount, 0.0);
    }

    void checkBalance() const
    {
        cout << "\nCurrent Balance: NPR "
             << fixed << setprecision(2) << balance << endl;
    }
};

// =====================================================
// PART 3: SAVINGS ACCOUNT - INHERITANCE
// =====================================================
class SavingsAccount : public Account
{
private:
    double interestRate;

public:
    SavingsAccount(int accNo, int custID, double bal,
                   double rate, string status)
        : Account(accNo, custID, bal, "Savings", status),
          interestRate(rate) {}

    double getInterestRate() const { return interestRate; }

    void displayAccountDetails() const override
    {
        Account::displayAccount();
        cout << "Interest Rate : " << interestRate << "%\n";
    }
};

// =====================================================
// PART 4: CURRENT ACCOUNT - INHERITANCE
// =====================================================
class CurrentAccount : public Account
{
private:
    double overdraftLimit;

public:
    CurrentAccount(int accNo, int custID, double bal,
                   double limit, string status)
        : Account(accNo, custID, bal, "Current", status),
          overdraftLimit(limit) {}

    double getOverdraftLimit() const { return overdraftLimit; }

    bool withdraw(double amount) override
    {
        return withdrawWithinLimit(amount, overdraftLimit);
    }

    void displayAccountDetails() const override
    {
        Account::displayAccount();
        cout << "Overdraft Limit : NPR "
             << fixed << setprecision(2) << overdraftLimit << endl;
    }
};

// =====================================================
// PART 5: TRANSACTION CLASS
// =====================================================
class Transaction
{
private:
    int transactionID;
    int accountNumber;
    string type;
    double amount;
    string date;

public:
    Transaction(int id, int accNo, string t, double amt, string d)
        : transactionID(id), accountNumber(accNo),
          type(t), amount(amt), date(d) {}

    int getAccountNumber() const
    {
        return accountNumber;
    }

    int getTransactionID() const { return transactionID; }
    string getType() const { return type; }
    double getAmount() const { return amount; }
    string getDate() const { return date; }

    void displayTransaction() const
    {
        cout << "\nTransaction ID : " << transactionID;
        cout << "\nAccount Number : " << accountNumber;
        cout << "\nType           : " << type;
        cout << "\nAmount         : NPR "
             << fixed << setprecision(2) << amount;
        cout << "\nDate           : " << date << endl;
    }
};


// =====================================================
// PART 8: ADMIN CLASS - LOGIN AUTHENTICATION
// =====================================================
class Admin
{
private:
    string username;
    string password;

public:
    Admin()
    {
        username = "admin";
        password = "1234";
    }

    bool login()
    {
        string enteredUsername;
        string enteredPassword;

        cout << "\n========== ADMIN LOGIN ==========\n";
        cout << "Enter Username: ";
        cin >> enteredUsername;

        cout << "Enter Password: ";
        cin >> enteredPassword;

        if (enteredUsername == username &&
            enteredPassword == password)
        {
            cout << "\nLogin successful!\n";
            return true;
        }

        cout << "\nInvalid username or password!\n";
        return false;
    }
};

// =====================================================
// PART 7: BANK CLASS - CENTRAL SYSTEM CONTROLLER
// =====================================================
class Bank
{
private:
    vector<Customer> customers;
    vector<unique_ptr<Account>> accounts;
    vector<Transaction> transactions;
    Admin admin;

    int nextCustomerID;
    int nextAccountNumber;
    int nextTransactionID;

    // ---------- PART 9: FILE SAVING FUNCTIONS ----------
    void saveCustomers() const
    {
        ofstream file("customers.txt");
        if (!file)
        {
            cout << "Error: Could not save customers.txt\n";
            return;
        }

        for (const Customer& c : customers)
        {
            file << c.getCustomerID() << '|'
                 << c.getName() << '|'
                 << c.getAddress() << '|'
                 << c.getPhone() << '|'
                 << c.getEmail() << '\n';
        }
    }

    void saveAccounts() const
    {
        ofstream file("accounts.txt");
        if (!file)
        {
            cout << "Error: Could not save accounts.txt\n";
            return;
        }

        file << setprecision(17);
        for (const auto& account : accounts)
        {
            const SavingsAccount* savings =
                dynamic_cast<const SavingsAccount*>(account.get());
            const CurrentAccount* current =
                dynamic_cast<const CurrentAccount*>(account.get());

            if (savings)
            {
                file << "SAVINGS|" << savings->getAccountNumber() << '|'
                     << savings->getCustomerID() << '|'
                     << savings->getBalance() << '|'
                     << savings->getAccountStatus() << '|'
                     << savings->getInterestRate() << "|0\n";
            }
            else if (current)
            {
                file << "CURRENT|" << current->getAccountNumber() << '|'
                     << current->getCustomerID() << '|'
                     << current->getBalance() << '|'
                     << current->getAccountStatus() << "|0|"
                     << current->getOverdraftLimit() << '\n';
            }
        }
    }

    void saveTransactions() const
    {
        ofstream file("transactions.txt");
        if (!file)
        {
            cout << "Error: Could not save transactions.txt\n";
            return;
        }

        file << setprecision(17);
        for (const Transaction& t : transactions)
        {
            file << t.getTransactionID() << '|'
                 << t.getAccountNumber() << '|'
                 << t.getType() << '|'
                 << t.getAmount() << '|'
                 << t.getDate() << '\n';
        }
    }

    // ---------- PART 9: FILE LOADING FUNCTIONS ----------
    void loadCustomers()
    {
        ifstream file("customers.txt");
        if (!file) return; // First run: file does not exist yet.

        string line;
        int highestID = 1000;
        while (getline(file, line))
        {
            stringstream ss(line);
            string idText, name, address, phone, email;
            if (!getline(ss, idText, '|') ||
                !getline(ss, name, '|') ||
                !getline(ss, address, '|') ||
                !getline(ss, phone, '|') ||
                !getline(ss, email))
                continue;

            try
            {
                int id = stoi(idText);
                customers.emplace_back(id, name, address, phone, email);
                if (id > highestID) highestID = id;
            }
            catch (const exception&) { continue; }
        }
        nextCustomerID = highestID + 1;
    }

    void loadAccounts()
    {
        ifstream file("accounts.txt");
        if (!file) return;

        string line;
        int highestNumber = 5000;
        while (getline(file, line))
        {
            stringstream ss(line);
            string type, accText, customerText, balanceText;
            string status, interestText, overdraftText;
            if (!getline(ss, type, '|') ||
                !getline(ss, accText, '|') ||
                !getline(ss, customerText, '|') ||
                !getline(ss, balanceText, '|') ||
                !getline(ss, status, '|') ||
                !getline(ss, interestText, '|') ||
                !getline(ss, overdraftText))
                continue;

            try
            {
                int accNo = stoi(accText);
                int customerID = stoi(customerText);
                double balance = stod(balanceText);

                if (type == "SAVINGS")
                {
                    double rate = stod(interestText);
                    accounts.push_back(make_unique<SavingsAccount>(
                        accNo, customerID, balance, rate, status));
                }
                else if (type == "CURRENT")
                {
                    double limit = stod(overdraftText);
                    accounts.push_back(make_unique<CurrentAccount>(
                        accNo, customerID, balance, limit, status));
                }
                else continue;

                if (accNo > highestNumber) highestNumber = accNo;
            }
            catch (const exception&) { continue; }
        }
        nextAccountNumber = highestNumber + 1;
    }

    void loadTransactions()
    {
        ifstream file("transactions.txt");
        if (!file) return;

        string line;
        int highestID = 0;
        while (getline(file, line))
        {
            stringstream ss(line);
            string idText, accText, type, amountText, date;
            if (!getline(ss, idText, '|') ||
                !getline(ss, accText, '|') ||
                !getline(ss, type, '|') ||
                !getline(ss, amountText, '|') ||
                !getline(ss, date))
                continue;

            try
            {
                int id = stoi(idText);
                int accNo = stoi(accText);
                double amount = stod(amountText);
                transactions.emplace_back(id, accNo, type, amount, date);
                if (id > highestID) highestID = id;
            }
            catch (const exception&) { continue; }
        }
        nextTransactionID = highestID + 1;
    }

    void loadAllData()
    {
        loadCustomers();
        loadAccounts();
        loadTransactions();
    }

    void saveAllData() const
    {
        saveCustomers();
        saveAccounts();
        saveTransactions();
    }

    Account* findAccount(int accNo)
    {
        for (const auto& account : accounts)
        {
            if (account->getAccountNumber() == accNo)
                return account.get();
        }
        return nullptr;
    }

    bool customerExists(int id) const
    {
        for (const Customer& customer : customers)
        {
            if (customer.getCustomerID() == id)
                return true;
        }
        return false;
    }

    void addTransaction(int accNo, const string& type,
                        double amount, const string& date)
    {
        transactions.emplace_back(
            nextTransactionID, accNo, type, amount, date
        );
        nextTransactionID++;
        saveTransactions();
    }

    string getTransactionDate()
    {
        string date;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Transaction Date (DD/MM/YYYY): ";
        getline(cin, date);
        return date;
    }

    void addCustomer()
    {
        string name, address, phone, email;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\nEnter Customer Name: ";
        getline(cin, name);
        cout << "Enter Address: ";
        getline(cin, address);
        cout << "Enter Phone Number: ";
        getline(cin, phone);
        cout << "Enter Email: ";
        getline(cin, email);

        customers.emplace_back(
            nextCustomerID, name, address, phone, email
        );

        cout << "\nCustomer added successfully!";
        cout << "\nCustomer ID: " << nextCustomerID << endl;
        nextCustomerID++;
        saveCustomers();
    }

    void displayAllCustomers() const
    {
        if (customers.empty())
        {
            cout << "\nNo customers found!\n";
            return;
        }

        for (const Customer& customer : customers)
        {
            customer.displayCustomer();
            cout << "-----------------------------\n";
        }
    }

    void searchCustomer() const
    {
        int id;
        cout << "\nEnter Customer ID: ";
        if (!readIntegerInput(id)) return;

        for (const Customer& customer : customers)
        {
            if (customer.getCustomerID() == id)
            {
                cout << "\nCustomer Found!";
                customer.displayCustomer();
                return;
            }
        }
        cout << "\nCustomer not found!\n";
    }

    void updateCustomerDetails()
    {
        int id;
        cout << "\nEnter Customer ID to Update: ";
        if (!readIntegerInput(id)) return;

        for (Customer& customer : customers)
        {
            if (customer.getCustomerID() == id)
            {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                customer.updateCustomer();
                saveCustomers();
                return;
            }
        }
        cout << "\nCustomer not found!\n";
    }

    void customerMenu()
    {
        int choice;
        do
        {
            cout << "\n========== CUSTOMER MANAGEMENT ==========\n";
            cout << "1. Add Customer\n";
            cout << "2. Display All Customers\n";
            cout << "3. Search Customer\n";
            cout << "4. Update Customer\n";
            cout << "5. Back to Main Menu\n";
            cout << "Enter Choice: ";
            if (!readIntegerInput(choice)) choice = 0;

            switch (choice)
            {
            case 1: addCustomer(); break;
            case 2: displayAllCustomers(); break;
            case 3: searchCustomer(); break;
            case 4: updateCustomerDetails(); break;
            case 5: cout << "\nReturning to Main Menu...\n"; break;
            default: cout << "\nInvalid choice!\n";
            }
        } while (choice != 5);
    }

    void createAccount()
    {
        if (customers.empty())
        {
            cout << "\nPlease add a customer first!\n";
            return;
        }

        int customerID, typeChoice;
        double initialBalance;

        cout << "\nEnter Customer ID: ";
        if (!readIntegerInput(customerID)) return;

        if (!customerExists(customerID))
        {
            cout << "\nCustomer not found!\n";
            return;
        }

        cout << "\nSelect Account Type:\n";
        cout << "1. Savings\n";
        cout << "2. Current\n";
        cout << "Enter Choice: ";
        if (!readIntegerInput(typeChoice)) return;

        if (typeChoice != 1 && typeChoice != 2)
        {
            cout << "\nInvalid account type!\n";
            return;
        }

        cout << "Enter Initial Balance: NPR ";
        if (!readDoubleInput(initialBalance)) return;

        if (initialBalance < 0)
        {
            cout << "\nInitial balance cannot be negative!\n";
            return;
        }

        if (typeChoice == 1)
        {
            accounts.push_back(make_unique<SavingsAccount>(
                nextAccountNumber, customerID,
                initialBalance, 5.0, "Active"
            ));
        }
        else
        {
            accounts.push_back(make_unique<CurrentAccount>(
                nextAccountNumber, customerID,
                initialBalance, 10000.0, "Active"
            ));
        }

        cout << "\nAccount created successfully!";
        cout << "\nAccount Number: " << nextAccountNumber << endl;

        int createdAccountNumber = nextAccountNumber;
        nextAccountNumber++;
        saveAccounts();

        if (initialBalance > 0)
        {
            string date = getTransactionDate();
            addTransaction(createdAccountNumber, "Opening Balance",
                           initialBalance, date);
        }
    }

    void displayAllAccounts() const
    {
        if (accounts.empty())
        {
            cout << "\nNo accounts found!\n";
            return;
        }

        for (const auto& account : accounts)
        {
            account->displayAccountDetails();
            cout << "-----------------------------\n";
        }
    }

    void searchAccount()
    {
        int accNo;
        cout << "\nEnter Account Number: ";
        if (!readIntegerInput(accNo)) return;

        Account* account = findAccount(accNo);
        if (account == nullptr)
        {
            cout << "\nAccount not found!\n";
            return;
        }

        cout << "\nAccount Found!";
        account->displayAccountDetails();
    }

    void closeAccount()
    {
        int accNo;
        cout << "\nEnter Account Number to Close: ";
        if (!readIntegerInput(accNo)) return;

        Account* account = findAccount(accNo);
        if (account == nullptr)
        {
            cout << "\nAccount not found!\n";
            return;
        }

        if (account->getAccountStatus() == "Closed")
        {
            cout << "\nAccount is already closed!\n";
            return;
        }

        if (account->getBalance() != 0.0)
        {
            cout << "\nCannot close an account with an outstanding balance.\n";
            cout << "Clear the balance or repay any overdraft first.\n";
            return;
        }

        account->setAccountStatus("Closed");
        saveAccounts();
        cout << "\nAccount closed successfully!\n";
    }

    void depositMoney()
    {
        int accNo;
        double amount;

        cout << "\nEnter Account Number: ";
        if (!readIntegerInput(accNo)) return;

        Account* account = findAccount(accNo);
        if (account == nullptr)
        {
            cout << "\nAccount not found!\n";
            return;
        }

        cout << "Enter Deposit Amount: NPR ";
        if (!readDoubleInput(amount)) return;

        if (!account->deposit(amount))
        {
            cout << "\nDeposit failed! Check account status and amount.\n";
            return;
        }

        account->checkBalance();
        string date = getTransactionDate();
        addTransaction(accNo, "Deposit", amount, date);
        saveAccounts();
        cout << "\nDeposit successful and transaction recorded!\n";
    }

    void withdrawMoney()
    {
        int accNo;
        double amount;

        cout << "\nEnter Account Number: ";
        if (!readIntegerInput(accNo)) return;

        Account* account = findAccount(accNo);
        if (account == nullptr)
        {
            cout << "\nAccount not found!\n";
            return;
        }

        cout << "Enter Withdrawal Amount: NPR ";
        if (!readDoubleInput(amount)) return;

        if (!account->withdraw(amount))
        {
            cout << "\nWithdrawal failed! Check balance, account status, or amount.\n";
            return;
        }

        account->checkBalance();
        string date = getTransactionDate();
        addTransaction(accNo, "Withdrawal", amount, date);
        saveAccounts();
        cout << "\nWithdrawal successful and transaction recorded!\n";
    }

    void checkAccountBalance()
    {
        int accNo;
        cout << "\nEnter Account Number: ";
        if (!readIntegerInput(accNo)) return;

        Account* account = findAccount(accNo);
        if (account == nullptr)
        {
            cout << "\nAccount not found!\n";
            return;
        }

        account->checkBalance();
    }

    void transferMoney()
    {
        int senderAccNo, receiverAccNo;
        double amount;

        cout << "\nEnter Sender Account Number: ";
        if (!readIntegerInput(senderAccNo)) return;
        cout << "Enter Receiver Account Number: ";
        if (!readIntegerInput(receiverAccNo)) return;

        if (senderAccNo == receiverAccNo)
        {
            cout << "\nCannot transfer to the same account!\n";
            return;
        }

        Account* sender = findAccount(senderAccNo);
        Account* receiver = findAccount(receiverAccNo);

        if (sender == nullptr || receiver == nullptr)
        {
            cout << "\nSender or receiver account not found!\n";
            return;
        }

        if (sender->getAccountStatus() != "Active" ||
            receiver->getAccountStatus() != "Active")
        {
            cout << "\nBoth accounts must be active!\n";
            return;
        }

        cout << "Enter Transfer Amount: NPR ";
        if (!readDoubleInput(amount)) return;

        if (amount <= 0)
        {
            cout << "\nInvalid transfer amount!\n";
            return;
        }

        if (!sender->withdraw(amount))
        {
            cout << "\nTransfer failed! Insufficient balance or withdrawal rejected.\n";
            return;
        }

        // The receiver was checked as active and the amount is positive,
        // so this deposit should succeed under the Account rules.
        if (!receiver->deposit(amount))
        {
            sender->deposit(amount); // Roll back sender's withdrawal.
            cout << "\nTransfer failed. Sender balance was restored.\n";
            return;
        }

        string date = getTransactionDate();
        addTransaction(senderAccNo, "Transfer Out", amount, date);
        addTransaction(receiverAccNo, "Transfer In", amount, date);
        saveAccounts();

        cout << "\nTransfer successful!\n";
        cout << "Transferred Amount: NPR "
             << fixed << setprecision(2) << amount << endl;
        cout << "Sender Account: " << senderAccNo << endl;
        cout << "Receiver Account: " << receiverAccNo << endl;
    }

    void showTransactionHistory()
    {
        if (transactions.empty())
        {
            cout << "\nNo transactions available!\n";
            return;
        }

        int accNo;
        cout << "\nEnter Account Number: ";
        if (!readIntegerInput(accNo)) return;

        bool found = false;
        cout << "\n========== TRANSACTION HISTORY ==========\n";

        for (const Transaction& transaction : transactions)
        {
            if (transaction.getAccountNumber() == accNo)
            {
                transaction.displayTransaction();
                cout << "----------------------------------------\n";
                found = true;
            }
        }

        if (!found)
            cout << "\nNo transactions found for this account.\n";
    }

    void accountMenu()
    {
        int choice;
        do
        {
            cout << "\n========== ACCOUNT MANAGEMENT ==========\n";
            cout << "1. Create New Account\n";
            cout << "2. Display All Accounts\n";
            cout << "3. Search Account\n";
            cout << "4. Close Account\n";
            cout << "5. Deposit Money\n";
            cout << "6. Withdraw Money\n";
            cout << "7. Check Account Balance\n";
            cout << "8. Back to Main Menu\n";
            cout << "Enter Choice: ";
            if (!readIntegerInput(choice)) choice = 0;

            switch (choice)
            {
            case 1: createAccount(); break;
            case 2: displayAllAccounts(); break;
            case 3: searchAccount(); break;
            case 4: closeAccount(); break;
            case 5: depositMoney(); break;
            case 6: withdrawMoney(); break;
            case 7: checkAccountBalance(); break;
            case 8: cout << "\nReturning to Main Menu...\n"; break;
            default: cout << "\nInvalid choice!\n";
            }
        } while (choice != 8);
    }


    // ---------- Admin Panel ----------
    void adminPanel()
    {
        int choice;

        do
        {
            cout << "\n========== ADMIN PANEL ==========\n";
            cout << "1. View All Customers\n";
            cout << "2. View All Accounts\n";
            cout << "3. View Bank Information\n";
            cout << "4. View Transaction History\n";
            cout << "5. Logout\n";
            cout << "\nEnter your choice: ";
            if (!readIntegerInput(choice)) choice = 0;

            switch (choice)
            {
            case 1:
                displayAllCustomers();
                break;
            case 2:
                displayAllAccounts();
                break;
            case 3:
                displayBankInfo();
                break;
            case 4:
                showTransactionHistory();
                break;
            case 5:
                cout << "\nAdmin logged out successfully!\n";
                break;
            default:
                cout << "\nInvalid choice! Try again.\n";
            }
        } while (choice != 5);
    }

    // ---------- Admin Login ----------
    void adminLogin()
    {
        if (admin.login())
        {
            cout << "\nWelcome to the Admin Panel!\n";
            adminPanel();
        }
    }


public:
    Bank()
        : nextCustomerID(1001),
          nextAccountNumber(5001),
          nextTransactionID(1)
    {
        loadAllData();
    }

    void displayBankInfo() const
    {
        cout << "\n================================\n";
        cout << "       BANK INFORMATION\n";
        cout << "================================\n";
        cout << "Total Customers : " << customers.size() << endl;
        cout << "Total Accounts  : " << accounts.size() << endl;
        cout << "Transactions    : " << transactions.size() << endl;
    }

    void run()
    {
        int choice;
        do
        {
            cout << "\n========================================\n";
            cout << "       BANK MANAGEMENT SYSTEM\n";
            cout << "========================================\n";
            cout << "1. Customer Management\n";
            cout << "2. Account Management\n";
            cout << "3. Deposit Money\n";
            cout << "4. Withdraw Money\n";
            cout << "5. Transfer Money\n";
            cout << "6. Transaction History\n";
            cout << "7. Bank Information\n";
            cout << "8. Admin Login\n";
            cout << "9. Exit\n";
            cout << "\nEnter Your Choice: ";
            if (!readIntegerInput(choice)) choice = 0;

            switch (choice)
            {
            case 1: customerMenu(); break;
            case 2: accountMenu(); break;
            case 3: depositMoney(); break;
            case 4: withdrawMoney(); break;
            case 5: transferMoney(); break;
            case 6: showTransactionHistory(); break;
            case 7: displayBankInfo(); break;
            case 8:
                adminLogin();
                break;
            case 9:
                saveAllData();
                cout << "\nAll records saved successfully.\n";
                cout << "Thank you for using Bank Management System!\n";
                break;
            default:
                cout << "\nInvalid choice! Please try again.\n";
            }
        } while (choice != 9);
    }
};

// =====================================================
// PART 10: FINAL INTEGRATED MAIN FUNCTION
// =====================================================
int main()
{
    Bank myBank;
    myBank.run();
    return 0;
}
