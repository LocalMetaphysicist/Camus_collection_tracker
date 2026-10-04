#include "logger.h"

Logger::Logger(){
    //Default Constructor, opens default logfile
    log.open("logs.log",std::ios::app);
    if(!log.is_open()){
        std::cout<<"Log file failed to create/open! \n";
    }
    else{
        log<<"Log file successfully accessed. Hello World! \n";
    }
}

Logger::Logger(std::string file){
    //Constructor with specified filepath, opens logfile at that filepath
    log.open(file, std::ios::app);
    if(!log.is_open()){
        std::cout<<"Log file failed to create/open! \n";
    }
    else{
        log<<"Log file successfully accessed. Hello World! \n";
    }
}

Logger::~Logger(){
    //Destructor
    if (log.is_open()){
        log<<"Closing log. Bye bye!"<<"\n";
        log.close();
    }
    else{
        std::cout<<"Log file never opened!"<<"\n";
    }
}

void Logger::info(std::string inf){
    //Information adder
    if (log.is_open()){
        log<<"INFO: "<<inf<<"\n";
    };
}

void Logger::warning(std::string warn){
    //warning adder
    if (log.is_open()){
        log<<"WARNING: "<<warn<<"\n";
    }
}

void Logger::error(std::string err){
    //error adder
    if (log.is_open()){
        log<<"ERROR: "<<err<<"\n";
    }
}