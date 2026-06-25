#include <iostream>
#include <mysql/jdbc.h>

using namespace std;

int main() {
    try {
        sql::mysql::MySQL_Driver *driver;
        sql::Connection *con;

        driver = sql::mysql::get_mysql_driver_instance();
        con = driver->connect("tcp://127.0.0.1:3306", "root", "your_password");

        con->setSchema("your_database_name");

        cout << "Connected to MySQL successfully!" << endl;

        delete con;
    }
    catch (sql::SQLException &e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
