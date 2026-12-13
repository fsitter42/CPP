#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <cstdlib>

std::map<int, double> BitcoinExchange::db_;

void BitcoinExchange::convertCsv(std::string& line)
{
    int year;
    int month;
    int day;
    int date;
    double fvalue;
    std::string value;

    value = line.substr(11);
    year = std::atoi(line.substr(0, 4).c_str());
    month = std::atoi(line.substr(5, 2).c_str());
    day = std::atoi(line.substr(8, 2).c_str());
    date = year * 10000 + month * 100 + day;
    fvalue = std::strtod(value.c_str(), NULL);
    db_[date] = fvalue;
    return ;
}

int BitcoinExchange::run(const char *file)
{
    std::ifstream   inf;
    std::string     line;

    
    if (!file)
    {
        std::cout << "Error: could not open file.\n";
        return (1);
    }
    inf.open("data.csv");
    if (!inf)
    {
        std::cout << "Error: could not open database.\n";
        return (1);
    }
    std::getline(inf, line);
    while (std::getline(inf, line))
    {
        convertCsv(line);
    }
    inf.close();
    if (db_.size() >= 1)
        doit(file);
    else
    {
        std::cout << "Error: No price data.\n";
        return (1);
    }
    return (0);
}
