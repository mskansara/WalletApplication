#include <iostream>
#include <map>
#include <array>
#include <typeinfo>
#include "connection.h"
#include <sqlite3.h>

using namespace connection;

using namespace std;

class Bank
{
private:
    map<int, array<string, 3>> customers = {
        {1234, {"90223", "Manthan", "10000.0"}},
        {2345, {"90224", "John", "50000.0"}},
        {3456, {"90225", "Doe", "60000.0"}},
    };

public:
    array<string, 3> checkPin(int pin)
    {
        auto comp = customers.key_comp();

        for (const auto &pair : customers)
        {
            if (!(comp(pair.first, pin) || comp(pin, pair.first)))
            {
                // cout << pair.first << endl;
                array<string, 3> customer = customers[pair.first];

                return customer;
            }
        }
        return {"Invalid pin"};
    }
    array<string, 3> findCustomerByAccountNumber(string accountNumber)
    {

        for (auto pair : customers)
        {
            array<string, 3> temp = customers[pair.first];

            if ((temp[0].compare(accountNumber)) == 0)
            {

                return temp;
            }
        }
        return {"Incorrect account number"};
    }
};

class Customer : public Bank
{

private:
    string customerName;
    string accountNumber;
    float balance;

public:
    Customer() {}
    Customer(string customerName, string accountNumber, float balance)
    {

        this->customerName = customerName;
        this->accountNumber = accountNumber;
        this->balance = balance;
    }
    string getCustomerName()
    {
        return customerName;
    }

    float checkBalance()
    {
        cout << endl
             << "Your balance is Rs. " << balance << endl;

        return balance;
    }
    float withdrawMoney(int amount)
    {

        if (amount > balance)
        {
            cout << "Insufficient amount.";
        }
        else
        {
            balance = balance - amount;
            return balance;
        }
        return 0.0;
    }
    float depositMoney(float amount)
    {
        balance = balance + amount;
        return balance;
    }
    bool sendMoney(Customer sender, Customer receiver, float amount)
    {
        if (amount > sender.checkBalance())
        {
            cout << "You have insufficient balance";
            return false;
        }
        else
        {
            receiver.depositMoney(amount);
            sender.withdrawMoney(amount);
            return true;
        }
    }
    int displayOptions(string customerName)
    {
        cout << "Welcome " << customerName << endl;
        cout << endl
             << "Please select the option - " << endl;
        cout << "1. Check balance" << endl;
        cout << "2. Withdraw money" << endl;
        cout << "3. Deposit money" << endl;
        cout << "4. Send money" << endl;
        cout << "5. Logout" << endl;
        int option;
        cin >> option;
        return option;
    }
};

int main(int argc, char **argv)
{
    sqliteconnection sqlconnect;
    const char *filename = "walletapplicationdb.sqlite3";
    sqlite3 *db;
    bool connectDB = sqlconnect.openDB(filename, &db);
    cout << "Connection to database - " << connectDB;
    int option;
    int pin;
    cout << "Welcome to the banking application" << endl;
    cout << "Enter your pin to continue" << endl;
    cin >> pin;
    Customer customer;
    array<string, 3> loggedInCustomer;
    loggedInCustomer = customer.checkPin(pin);

    if (loggedInCustomer[0] != "Invalid pin")
    {

        Customer currentCustomer((string)loggedInCustomer[1], (string)loggedInCustomer[0], stof(loggedInCustomer[2]));

        while (1)
        {
            option = customer.displayOptions(currentCustomer.getCustomerName());
            if (option == 1)
            {
                currentCustomer.checkBalance();
            }
            else if (option == 2)
            {
                int amount;
                cout << "Enter the amount to withdraw - " << endl;
                cin >> amount;
                currentCustomer.withdrawMoney(amount);
                currentCustomer.checkBalance();
            }
            else if (option == 3)
            {
                int amount;
                cout << "Enter the amount to deposit - " << endl;
                cin >> amount;
                currentCustomer.depositMoney(amount);
                currentCustomer.checkBalance();
            }
            else if (option == 4)
            {
                string receiverAccountNumber;
                cout << "Enter the account number to send the money - " << endl;
                cin >> receiverAccountNumber;

                array<string, 3> receiverAccountDetails = currentCustomer.findCustomerByAccountNumber(receiverAccountNumber);
                Customer receiver((string)receiverAccountDetails[1], (string)receiverAccountDetails[0], stof(receiverAccountDetails[2]));
                cout << "Enter the amount you wish to transfer - Rs. ";
                float amount;
                cin >> amount;
                receiver.depositMoney(amount);
                currentCustomer.withdrawMoney(amount);
                currentCustomer.checkBalance();
                receiver.checkBalance();
            }
            else if (option == 5)
            {
                cout << "Thank you for banking with us." << endl;

                break;
            }
            else
            {
                cout << "Invalid option.";
            }
        }
    }
    else
    {
        cout << "You have entered the wrong pin" << endl;
    }
}