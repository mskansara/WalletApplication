#include <iostream>
#include <sqlite3.h>
using namespace std;

sqlite3 *db;
const char *filename = "walletapplicationdb.sqlite3";

bool openDB(const char *filename, sqlite3 **database)
{
    int rc = sqlite3_open(filename, database);
    if (rc == SQLITE_OK)
    {
        cout << "Opened database successfully" << endl;
        return true;
    }
    else
    {
        cout << "Database could not be opened: " << sqlite3_errmsg(*database) << endl;
        return false;
    }
}

void createTable()
{
    string sql = "CREATE TABLE customer("
                 "ID INT PRIMARY KEY     NOT NULL, "
                 "name           TEXT    NOT NULL, "
                 "account_number          TEXT     NOT NULL, "
                 "pin            INT     NOT NULL, "
                 "balance        REAL(50));";

    int exit = 0;
    if (openDB(filename, &db) == true)
    {
        char *messageError;
        exit = sqlite3_exec(db, sql.c_str(), NULL, 0, &messageError);

        if (exit != SQLITE_OK)
        {
            cerr << "Error creating table - "
                 << messageError << endl;
            sqlite3_free(messageError);
        }
        else
        {
            cout << "Table created successfully" << endl;
        }
        sqlite3_close(db);
    }
}

void createAccount();
void login();
void deleteAccount();
void findCustomerByAccountNumber(string accountNumber);
void depositMoney(float amount);
void sendMoney(string receiver, string sender, float amount);
void checkBalance();

int main()
{

    // openDB(filename, &db);
    createTable();

    // Don't forget to close the database when done

    return 0;
}