#include "db_logger.h"
#include <cstdlib>
#include <iostream>
#include <memory>
#include <mysql/jdbc.h>
#include <sstream>
#include <string>

using std::string;

static string readEnvOrDefault(const char* key, const string& fallback) {
    const char* value = std::getenv(key);
    if (value == nullptr || *value == '\0') {
        return fallback;
    }
    return value;
}

bool logConversation(const string& question, const string& response) {
    try {
        const string host = readEnvOrDefault("MYSQL_HOST", "127.0.0.1");
        const string port = readEnvOrDefault("MYSQL_PORT", "3306");
        const string user = readEnvOrDefault("MYSQL_USER", "root");
        const string password = readEnvOrDefault("MYSQL_PASSWORD", "Amiable@2005");
        const string database = readEnvOrDefault("MYSQL_DATABASE", "ai_personal");

        std::ostringstream url;
        url << "tcp://" << host << ":" << port;

        sql::mysql::MySQL_Driver* driver = sql::mysql::get_mysql_driver_instance();
        std::unique_ptr<sql::Connection> con(driver->connect(url.str(), user, password));
        con->setSchema(database);

        {
            std::unique_ptr<sql::PreparedStatement> createStmt(
                con->prepareStatement(
                    "CREATE TABLE IF NOT EXISTS ai_chat_logs ("
                    "id BIGINT PRIMARY KEY AUTO_INCREMENT, "
                    "question TEXT NOT NULL, "
                    "response TEXT NOT NULL, "
                    "created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP)"
                )
            );
            createStmt->execute();
        }

        std::unique_ptr<sql::PreparedStatement> insertStmt(
            con->prepareStatement("INSERT INTO ai_chat_logs(question, response) VALUES(?, ?)")
        );
        insertStmt->setString(1, question);
        insertStmt->setString(2, response);
        insertStmt->execute();

        return true;
    } catch (const sql::SQLException& e) {
        std::cerr << "MySQL error: " << e.what() << '\n';
        return false;
    } catch (const std::exception& e) {
        std::cerr << "DB logger error: " << e.what() << '\n';
        return false;
    }
}
