#ifndef LOGGER_H
#define LOGGER_H

#include <iostream>
#include <string>
#include <fstream>

class Logger{
    public:
        Logger();
        Logger(std::string file);
        ~Logger();

        void info(std::string inf);
        void warning(std::string warn);
        void error(std::string err);
    private:
        std::ofstream log;



};

#endif