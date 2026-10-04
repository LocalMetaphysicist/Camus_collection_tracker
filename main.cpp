#include "./log/logger.h"
#include "./db/dbhandler.h"

int main(){
    Logger logger;

    logger.info("Started");
    logger.warning("testwarn");
    logger.error("testerr");

    DBHandler dbhandler(logger, "test.db");

    return 0;
}