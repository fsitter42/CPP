#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <iomanip>
#include <map>

std::map<int, float> BitcoinExchange::db_;

bool BitcoinExchange::convertCsv(std::string& line)
{
    int year;
    int month;
    int day;
    int date;
    float fvalue;
    std::string value;

    value = line.substr(11);
    year = std::atoi(line.substr(0, 4).c_str());
    month = std::atoi(line.substr(5, 2).c_str());
    day = std::atoi(line.substr(8, 2).c_str());
    date = year * 10000 + month * 100 + day;
    fvalue = std::strtof(value.c_str(), NULL);
    db_[date] = fvalue;
    return (true);
}

void BitcoinExchange::run(const char *file)
{
    std::ifstream   inf;
    std::string     line;

    
    if (!file)
    {
        std::cerr << "ERROR: could not open file.\n";
        return ;
    }
    inf.open("data.csv");
    if (!inf)
    {
        std::cerr << "ERROR: could not open database.\n";
        return ;
    }
    std::getline(inf, line);
    while (std::getline(inf, line))
    {
        convertCsv(line);
    }
    doit(file); 
    return ;
}



//print
//for (std::map<int, float>::iterator it = db_.begin(); it != db_.end(); ++it)
    //std::cout << it->first << " " << it->second << std::endl;