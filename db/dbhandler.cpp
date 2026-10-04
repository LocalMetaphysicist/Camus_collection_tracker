#include "dbhandler.h"

DBHandler::DBHandler(Logger& logger): logger(logger) {//Default Constructor
    //Constructor sets the logger, opens the db, and creates the tables
    int result = sqlite3_open("collection.db", &db);

    if (result != SQLITE_OK){
        logger.error("Database failed to open!");
        logger.error("./collection.db");
        return;
    }else{
        sqlite3_exec(db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);
        Create_tables();
    }
}

DBHandler::DBHandler(Logger& logger, const std::string& file): logger(logger) {//Default Constructor
    //Constructor sets the logger, opens the db, and creates the tables
    int result = sqlite3_open(file.c_str(), &db);

    if (result != SQLITE_OK){
        logger.error("Database failed to open!");
        logger.error(file);
        return;
    }else{
        sqlite3_exec(db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);
        Create_tables();
    }
}

DBHandler::~DBHandler(){
    //Destructor closes db if the db was opened
    if (db != nullptr){
        logger.info("Closing Database...");
        sqlite3_close(db);
        logger.info("Database has been closed.");
    }
}

void DBHandler::Create_tables(){
    //Table formatting HARDCODED COULD CHANGE LATER
    //Right now hardcoded to handle the overall collecting table, vinyl, phys_game, book, warhammer, liquor,
    //price history
    std::string collectable = "CREATE TABLE IF NOT EXISTS COLLECTABLE("
                    "ID INTEGER PRIMARY KEY NOT NULL,"
                    "NAME TEXT NOT NULL,"
                    "CATEGORY TEXT NOT NULL,"
                    "DATE_ACQUIRED TEXT,"
                    "PURCHASE_PRICE REAL,"
                    "RELEASE_DATE TEXT NOT NULL );";
    std::string vinyl = "CREATE TABLE IF NOT EXISTS VINYL("
                    "ID INTEGER PRIMARY KEY,"
                    "ARTIST TEXT NOT NULL,"
                    "SIZE REAL NOT NULL,"
                    "QUALITY TEXT NOT NULL, "
                    "FOREIGN KEY(ID) REFERENCES COLLECTABLE(ID) );";
    std::string phys_game = "CREATE TABLE IF NOT EXISTS PHYS_GAME ("
                    "ID INTEGER PRIMARY KEY,"
                    "CONSOLE TEXT NOT NULL,"
                    "DEVELOPER TEXT NOT NULL,"
                    "QUALITY TEXT NOT NULL, "
                    "FOREIGN KEY(ID) REFERENCES COLLECTABLE(ID) );";
    std::string book = "CREATE TABLE IF NOT EXISTS BOOK ("
                    "ID INTEGER PRIMARY KEY, "
                    "AUTHOR TEXT NOT NULL,"
                    "PUBLISHER TEXT NOT NULL,"
                    "SERIES TEXT,"
                    "GENRE TEXT NOT NULL,"
                    "QUALITY TEXT NOT NULL,"
                    "FOREIGN KEY(ID) REFERENCES COLLECTABLE(ID) );";
    std::string warhammer = "CREATE TABLE IF NOT EXISTS WARHAMMER ("
                    "ID INTEGER PRIMARY KEY, "
                    "GAME_SYSTEM TEXT NOT NULL,"
                    "FACTION TEXT NOT NULL,"
                    "LEGENDS INTEGER NOT NULL,"
                    "IN_BOX INTEGER NOT NULL,"
                    "BUILT INTEGER NOT NULL,"
                    "PAINTED INTEGER NOT NULL,"
                    "FOREIGN KEY(ID) REFERENCES COLLECTABLE(ID) );";
    std::string liquor = "CREATE TABLE IF NOT EXISTS LIQUOR ("
                    "ID INTEGER PRIMARY KEY, "
                    "TYPE TEXT NOT NULL,"
                    "DISTILLARY TEXT NOT NULL,"
                    "OPENED INTEGER,"
                    "OPENED_DATE TEXT,"
                    "TASTING_NOTES TEXT,"
                    "FOREIGN KEY(ID) REFERENCES COLLECTABLE(ID) );";
    std::string price_history = "CREATE TABLE IF NOT EXISTS PRICE_HISTORY ("
                    "ID INTEGER PRIMARY KEY,"
                    "COLLECTABLE_ID INTEGER NOT NULL,"
                    "PRICE REAL NOT NULL,"
                    "DATE_CHECKED TEXT NOT NULL, "
                    "FOREIGN KEY(COLLECTABLE_ID) REFERENCES COLLECTABLE(ID) );";

    char* errorMessage = nullptr;

    int result = sqlite3_exec(db, collectable.c_str(), nullptr, nullptr, &errorMessage);
    if (result != SQLITE_OK){
        logger.error(errorMessage);
        sqlite3_free(errorMessage);
        return;
    } else{
        logger.info("Created/passed Collectable table.");
    }

    result = sqlite3_exec(db, vinyl.c_str(), nullptr, nullptr, &errorMessage);
    if (result != SQLITE_OK){
        logger.error(errorMessage);
        sqlite3_free(errorMessage);
        return;
    } else{
        logger.info("Created/passed Vinyl table.");
    }

    result = sqlite3_exec(db, phys_game.c_str(), nullptr, nullptr, &errorMessage);
    if (result != SQLITE_OK){
        logger.error(errorMessage);
        sqlite3_free(errorMessage);
        return;
    } else{
        logger.info("Created/passed Physical Game table.");
    }

    result = sqlite3_exec(db, book.c_str(), nullptr, nullptr, &errorMessage);
    if (result != SQLITE_OK){
        logger.error(errorMessage);
        sqlite3_free(errorMessage);
        return;
    } else{
        logger.info("Created/passed Book table.");
    }

    result = sqlite3_exec(db, warhammer.c_str(), nullptr, nullptr, &errorMessage);
    if (result != SQLITE_OK){
        logger.error(errorMessage);
        sqlite3_free(errorMessage);
        return;
    } else{
        logger.info("Created/passed Warhammer table.");
    }

    result = sqlite3_exec(db, liquor.c_str(), nullptr, nullptr, &errorMessage);
    if (result != SQLITE_OK){
        logger.error(errorMessage);
        sqlite3_free(errorMessage);
        return;
    } else{
        logger.info("Created/passed Liquor table.");
    }

    result = sqlite3_exec(db, price_history.c_str(), nullptr, nullptr, &errorMessage);
    if (result != SQLITE_OK){
        logger.error(errorMessage);
        sqlite3_free(errorMessage);
        return;
    } else{
        logger.info("Created/passed Price History table.");
    }
}