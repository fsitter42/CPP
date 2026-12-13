#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <cstdlib>

bool BitcoinExchange::parseDateAndConvert(std::string& line)
{
    int dayInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    char satoshiValue[13] = {48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 0};
    int year;
    int month;
    int day;
    int max;
    long    satoshi;
    int     date;
    
    std::string value = line.substr(13);
    year = std::atoi(line.substr(0, 4).c_str());
    month = std::atoi(line.substr(5, 2).c_str());
    day = std::atoi(line.substr(8, 2).c_str());
    if (month < 1 || month > 12 || day < 1)
    {
        std::cout << "Error: bad input => " << line << "\n";
        return (false);
    }
    max = dayInMonth[month - 1];
    if (month == 2)
    {
        if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
            max = 29;
    }
    if (day > max)
    {
        std::cout << "Error: bad input => " << line << "\n";
        return (false);
    }
    if (!satoshiNakamoto(&satoshiValue[0], value))
        return (false);
    satoshi = std::atol(satoshiValue);
    if (satoshi > 100000000000)
    {
        std::cout << "Error: too large a number.\n";
        return (false);
    }
    date = year * 10000 + month * 100 + day;
    std::map<int, double>::iterator it = db_.lower_bound(date);
    if (it != db_.begin() || (it == db_.begin() && it->first == date))
    {
        if (it == db_.end() ||it->first > date)
            it--;
        std::cout << line.substr(0, 10) << " => " << static_cast<double>(satoshi) / 100000000 << " = " << static_cast<double>(satoshi) / 100000000 * it->second << std::endl;
    }
    else
        std::cout << "Error: No price data.\n";
    return (true);
}

static bool pasrseString(std::string& line)
{
    if (line.size() < 14)
        return (false);
    if (!std::isdigit(static_cast<unsigned char>(line[0])))
        return (false);
    if (!std::isdigit(static_cast<unsigned char>(line[1])))
        return (false);
    if (!std::isdigit(static_cast<unsigned char>(line[2])))
        return (false);
    if (!std::isdigit(static_cast<unsigned char>(line[3])))
        return (false);
    if (line[4] != '-')
        return (false);
    if (!std::isdigit(static_cast<unsigned char>(line[5])))
        return (false);
    if (!std::isdigit(static_cast<unsigned char>(line[6])))
        return (false);
    if (line[7] != '-')
        return (false);
    if (!std::isdigit(static_cast<unsigned char>(line[8])))
        return (false);
    if (!std::isdigit(static_cast<unsigned char>(line[9])))
        return (false);
    if (line[10] != ' ')
        return (false);
    if (line[11] != '|')
        return (false);
    if (line[12] != ' ')
        return (false);
    if (!std::isdigit(static_cast<unsigned char>(line[13])))
        return (false);
    return (true);
}

void BitcoinExchange::doit(const char *file)
{
    std::ifstream   inf;
    std::string     line;

    inf.open(file);
    if (!inf)
    {
        std::cout << "Error: could not open file.\n";
        return ;
    }
    std::getline(inf, line);
    if (line != "date | value")
    {
        std::cout << "Error: First line needs to be date | value.\n";
        return ;
    }
    while (std::getline(inf, line))
    {
        if (!pasrseString(line))
        {
            std::string::size_type len = line.size();
            if (len >= 13)
                len = 10;
            std::string value = line.substr(len);
            std::string::size_type pos = value.find("-");
            if (pos == std::string::npos)
                std::cout << "Error: bad input => " << line << "\n";
            else  
                std::cout << "Error: not a positive number.\n";
            continue ;
        }
        if (!BitcoinExchange::parseDateAndConvert(line))
        {
            continue ;
        }
    }
    return ;
}