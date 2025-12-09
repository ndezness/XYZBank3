#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <stdexcept>
using namespace std;


// Transaction Class
class Transaction
{
private:
    double amount;
    string type;

public:
    Transaction(double a, string t)
        : amount(a), type(t) {}

    string report()
    {
        return type + ": $" + to_string(amount);
    }
};


// Base Account Class
class Account
{
protected:
    double balance;
    vector<Transaction> log;   // store transactions

public:
    Account(double init_balance)
    {
        if (init_balance >= 1000)
        {
            balance = init_balance;
        }
        else
        {
            balance = 0;
            cout << "Warning! Initial balance must be at least $1000.\n";
        }
    }

    // Add a transaction to the log
    void addTransaction(double amt, string type)
    {
        log.push_back(Transaction(amt, type));
    }

    double Deposit(double amount)
    {
        if (amount <= 0)
        {
            cout << "Invalid deposit.\n";
            return balance;
        }

        balance += amount;
        addTransaction(amount, "Deposit");

        return balance;
    }

    virtual double Withdraw(double amount)
    {
        if (amount > balance)
        {
            cout << "Insufficient funds.\n";
            return balance;
        }

        balance -= amount;
        addTransaction(amount, "Withdraw");

        return balance;
    }

    double GetBalance()
    {
        return balance;
    }

    // Build a formatted transaction report
    string report()
    {
        string output = " Transaction Report \n";
        for (Transaction &t : log)
        {
            output += t.report() + "\n";
        }
        output += "Final Balance: $" + to_string(balance) + "\n";
        return output;
    }

    // Save report to file
    void saveToFile()
    {
        try
        {
            ofstream file("C:\\transactions.txt");

            if (!file.is_open())
                throw runtime_error("Cannot open file.");

            file << report();
            file.close();

            cout << "Transactions saved to C:\\transactions.txt\n";
        }
        catch (exception &e)
        {
            cout << "File Error: " << e.what() << endl;
        }
    }
};

// Savings Account 

class SavingsAccount : public Account
{
private:
    float interestRate;

public:
    SavingsAccount(double init_balance, float rate)
        : Account(init_balance), interestRate(rate) {}

    double calcInterest()
    {
        double interest = balance * interestRate;
        addTransaction(interest, "Interest Added");
        return interest;
    }
};


// Chequing Account

class ChequingAccount : public Account
{
private:
    double transactionFee;

public:
    ChequingAccount(double init_balance, double fee)
        : Account(init_balance), transactionFee(fee) {}

    double Withdraw(double amount) override
    {
        if (amount + transactionFee > balance)
        {
            cout << "Insufficient funds including transaction fee.\n";
            return balance;
        }

        balance -= (amount + transactionFee);

        addTransaction(amount, "Withdraw");
        addTransaction(transactionFee, "Fee");

        return balance;
    }
};


// MAIN FUNCTION
int main()
{
    try
    {
        int type;

        cout << "Select Account Type:\n1. Savings\n2. Chequing\nEnter choice: ";
        cin >> type;

        double init_balance;
        cout << "Enter initial balance: ";
        cin >> init_balance;

        if (type == 1)
        {
            SavingsAccount acc(init_balance, 0.03f);
            int choice;
            double amt;

            while (true)
            {
                cout << "\n--- SAVINGS MENU ---\n";
                cout << "1. Balance\n2. Deposit\n3. Withdraw\n4. Add Interest\n5. Report\n6. Save to File\n7. Exit\nEnter: ";
                cin >> choice;

                switch (choice)
                {
                case 1:
                    cout << "Balance: $" << acc.GetBalance() << endl;
                    break;

                case 2:
                    cout << "Deposit amount: ";
                    cin >> amt;
                    acc.Deposit(amt);
                    break;

                case 3:
                    cout << "Withdraw amount: ";
                    cin >> amt;
                    acc.Withdraw(amt);
                    break;

                case 4:
                    cout << "Interest added: $" << acc.calcInterest() << endl;
                    break;

                case 5:
                    cout << acc.report() << endl;
                    break;

                case 6:
                    acc.saveToFile();
                    break;

                case 7:
                    return 0;

                default:
                    cout << "Invalid choice.\n";
                }
            }
        }
        else if (type == 2)
        {
            ChequingAccount acc(init_balance, 15.0);
            int choice;
            double amt;

            while (true)
            {
                cout << "\n--- CHEQUING MENU ---\n";
                cout << "1. Balance\n2. Deposit\n3. Withdraw\n4. Report\n5. Save to File\n6. Exit\nEnter: ";
                cin >> choice;

                switch (choice)
                {
                case 1:
                    cout << "Balance: $" << acc.GetBalance() << endl;
                    break;

                case 2:
                    cout << "Deposit amount: ";
                    cin >> amt;
                    acc.Deposit(amt);
                    break;

                case 3:
                    cout << "Withdraw amount: ";
                    cin >> amt;
                    acc.Withdraw(amt);
                    break;

                case 4:
                    cout << acc.report() << endl;
                    break;

                case 5:
                    acc.saveToFile();
                    break;

                case 6:
                    return 0;

                default:
                    cout << "Invalid choice.\n";
                }
            }
        }
        else
        {
            cout << "Invalid account type.\n";
        }
    }
    catch (...)
    {
        cout << "Unexpected error occurred.\n";
    }

    return 0;
}