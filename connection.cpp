#include <iostream>
#include <sqlite3.h>
using namespace std;

sqlite3* db;

void openDB(const char* filename, sqlite3** database) {
    int rc = sqlite3_open(filename, database);
    if (rc == SQLITE_OK) {
        cout << "Opened database successfully" << endl;
    } else {
        cout << "Database could not be opened: " << sqlite3_errmsg(*database) << endl;
    }
}

int main() {
    const char* filename = "db.sqlite3";
    openDB(filename, &db);
    
    // Don't forget to close the database when done
    if (db) {
        sqlite3_close(db);
    }
    
    return 0;
}