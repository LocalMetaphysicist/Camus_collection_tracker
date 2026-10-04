#ifndef DBHANDLER_H
#define DBHANDLER_H

#include "../log/logger.h"
#include <string>
#include <sqlite3.h>

class DBHandler{
    public:
        DBHandler(Logger& logger);
        DBHandler(Logger& logger, const std::string& file);
        ~DBHandler();

    private:
        sqlite3* db = nullptr;
        Logger& logger;

        void Create_tables();
        void insert();
        void remove();

};

#endif