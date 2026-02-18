#include <sqlite3.h>

// const char *filename = "walletapplicationdb.sqlite3";
namespace connection
{

    class sqliteconnection
    {
    public:
        bool openDB(const char *filename, sqlite3 **database);
        void createTable();
    };
}