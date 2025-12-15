#include <iostream>
#include <string>
#include <fstream>
#include <vector>
using namespace std;
 
//Create Transaction Class
class Transaction
{
private:
        double amount;
        string type;
public:
// constructor
        Transaction(double amt, string kind)
        {
            amount = amt;
            type = kind;
        }
        string report() const
        {
            return "Type: " + type + " | Amount: $" + to_string(amount);
        }
};
 
// Create Base Class
class Account // Create the class
{
private:
    double balance = 0; 
    vector<Transaction> log; // to store all transactions
 
public:
    // Constructor
    // initializing the account with a starting balance
    // A valid account should have a starting balance of atleast $1000
    Account(double init_balance)
    {
        if (init_balance >= 1000)
        {
            balance = init_balance;
        }
        else
        {
            balance = 0;
            cout << "Warning! The initial balance is invalid. Please enter $1000 or more." << endl;
        }
    }
    void addTransaction(double amount, string type)
    {
        try
        {
            Transaction t(amount, type);
            log.push_back(t);
        }
        catch (...)
        {
            cout << "Error recording transaction." << endl;
        }
    }
 
    // Deposit Function
    // this function allows ou to add funds to the account.
    double Deposit(double amount)
    {
        if (amount > 0)
        {
            balance = balance + amount;
            cout << amount << " deposited successfully." << endl;
        }
        else
        {
            cout << "Invalid amount. Deposit failed." << endl;
        }
        addTransaction(amount, "Deposit");
        return balance;
    }
 
    // Withdraw Function 
    // This function allows for withdrawal if account have enough available balance.
    virtual double Withdraw(double amount)
    {
        if (amount <= balance)
        {
            balance = balance - amount;
            cout << "Transaction completed" << endl;
        }
        else
        {
            cout << "Amount exceeded account balance." << endl;
        }
        addTransaction(amount, "Withdraw");
        return balance;
    }
 
    // GetBalance Function
    // this function is to return the balance
    double GetBalance()
    {
        return balance;
    }
 
    // SetBalance Function
    // this function is to add new deposited amount
    void SetBalance(double amount)
    {
        balance = amount;
        cout << "Balance has been updated to $" << balance << endl;
    }
    string report()
    {
        string output = "\n";
        for (const Transaction &t : log)
        {
            output += t.report() + "\n";
        }
        return output;
    }
 
protected:
    // This gives access to balance for child classes
    double &AccessBalance() { return balance; }
};
 
//   SAVINGS ACCOUNT CLASS
// This class inherits Account.
// It adds an interest rate and the ability to calculate interest.
 
class SavingsAccount : public Account
{
private:
    float interestRate; // interest rate
 
public:
     // Constructor includes initial balance and interest rate.
    // It calls the parent constructor for the balance.
    SavingsAccount(double init_balance, float rate)
        : Account(init_balance), interestRate(rate) {}
 
    // Calculate interest earned
    double calcInterest()
    {
        return GetBalance() * interestRate;
    }
};
 
//   CHEQUING ACCOUNT CLASS
// This class inherits Account.
// It adds a transaction fee and redefines the withdraw function.
class ChequingAccount : public Account
{
private:
    double transactionFee;
 
public:
// Constructor includes initial balance and fee.
// Calls the base (Account) constructor.
 
    ChequingAccount(double init_balance, double fee)
        : Account(init_balance), transactionFee(fee) {}
 
    // Override Withdraw
    // A fee is charged ONLY if the withdrawal is successful.
    double Withdraw(double amount) override
    {
        // Check if balance is enough to cover both amount and fee
        if (amount + transactionFee <= GetBalance())
        {
            AccessBalance() -= (amount + transactionFee);
            cout << "Transaction completed. Fee of $" << transactionFee << " applied." << endl;
        }
        else
        {
            cout << "Insufficient funds including transaction fee." << endl;
        }
 
    addTransaction(amount + transactionFee, "Withdraw + Fee");
        return GetBalance();
    }
};
 
 
// MAIN
// This is where the program runs.
int main()
{
    int type;
    cout << "Select Account Type:\n1. Savings\n2. Chequing\nEnter choice: ";
    cin >> type;
 
    double init_balance;
    cout << "Enter initial account balance: ";
    cin >> init_balance;
 
    int choice;
    double amount;
 
    if (type == 1)
    {
        // SAVINGS ACCOUNT
        SavingsAccount myaccount(init_balance, 0.03f);
 
        while (true)
        {
            cout << "\n===== XYZ BANK SAVINGS ATM =====" << endl;
            cout << "1. Check Balance" << endl;
            cout << "2. Deposit Money" << endl;
            cout << "3. Withdraw Money" << endl;
            cout << "4. Calculate Interest" << endl;
            cout << "5. View Transaction Report" << endl;
            cout << "6. Exit" << endl;
            cout << "Enter your choice: ";
            cin >> choice;
 
            switch (choice)
            {
            case 1:
                cout << "Current Balance: $" << myaccount.GetBalance() << endl;
                break;
 
            case 2:
                cout << "Enter amount to deposit: ";
                cin >> amount;
                myaccount.Deposit(amount);
                break;
 
            case 3:
                cout << "Enter amount to withdraw: ";
                cin >> amount;
                myaccount.Withdraw(amount);
                break;
 
            case 4:
                cout << "Interest Earned: $" << myaccount.calcInterest() << endl;
                cout << "Adding interest to your balance..." << endl;
                myaccount.Deposit(myaccount.calcInterest());
                break;
 
            case 5:
            {
                string output = myaccount.report();
                cout << output;
                try
                {
                    ofstream file("c:\\transactions.txt");
                    if (!file)
                        throw runtime_error("cannot open file.");
                    file << output;
                    file.close();
                    cout << "Transaction report saved to c:\\transaction.txt\n";
                }
                catch (exception &e)
                {
                    cout << "Error saving file: " << e.what() << endl;
                }
                break;
            }

 
            case 6:
                cout << "Thank you for using XYZ Bank ATM" << endl;
                return 0;
 
            default:
                cout << "Invalid choice. Please try again." << endl;
            }
        }
    }
    else if (type == 2)
    {
        // CHEQUING ACCOUNT
        ChequingAccount myaccount(init_balance, 15.00);
 
        while (true)
        {
            cout << "\n===== XYZ BANK CHEQUING ATM =====" << endl;
            cout << "1. Check Balance" << endl;
            cout << "2. Deposit Money" << endl;
            cout << "3. Withdraw Money" << endl;
            cout << "4. View Transaction Report" << endl;
            cout << "5. Exit" << endl;
            cout << "Enter your choice: ";
            cin >> choice;
 
            switch (choice)
            {
            case 1:
                cout << "Current Balance: $" << myaccount.GetBalance() << endl;
                break;
 
            case 2:
                cout << "Enter amount to deposit: ";
                cin >> amount;
                myaccount.Deposit(amount);
                break;
 
            case 3:
                cout << "Enter amount to withdraw: ";
                cin >> amount;
                myaccount.Withdraw(amount);
                break;
             case 4:
            {
                string output = myaccount.report();
                cout << output;
                try
                {
                    ofstream file("c:\\transactions.txt");
                    if (!file)
                        throw runtime_error("cannot open file.");
                    file << output;
                    file.close();
                    cout << "Transaction report saved to c:\\transaction.txt\n";
                }
                catch (exception &e)
                {
                    cout << "Error saving file: " << e.what() << endl;
                }
                break;
            }
 
            case 5:
                cout << "Thank you for using XYZ Bank ATM" << endl;
                return 0;
 
            default:
                cout << "Invalid choice. Please try again." << endl;
            }
        }
    }
    else
    {
        cout << "Invalid account type selected." << endl;
    }
 
    return 0;
}