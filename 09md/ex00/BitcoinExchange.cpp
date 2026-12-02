#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>

#include "BitcoinExchange.hpp"

std::map<int, long> BitcoinExchange::db_;

bool BitcoinExchange::satoshiNakamoto(char *dest, std::string& src)
{
    int i = 0;
    int j = 1;
    int pos = src.find('.');
    if (pos == -1)
    {
        while (src[i])
            i++;
        if (i > 4)
            return (false);
        std::cout << i << "\n";
        while (i - j >= 0)
        {
            dest[4 - j] = src[i - j];
            j++;
        }

        //if (src[0] != '0' || src[0] != '1')
    }
    std::cout << src << "\t";
    std::cout << dest << "\t";
    std::cout << pos << " NPOS\n";
    return (true);
}

bool BitcoinExchange::test2(std::string& line)
{
    int dayInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    char satoshiValue[13] = {48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 0};
    int year;
    int month;
    int day;
    int max;
    
    std::string value = line.substr(13);
    year = std::atoi(line.substr(0, 4).c_str());
    month = std::atoi(line.substr(5, 2).c_str());
    day = std::atoi(line.substr(8, 2).c_str());
    
    if (month < 1 || month > 12 || day < 1)
        return (false);
    max = dayInMonth[month - 1];
    if (month == 2)
    {
        if (year % 4 == 0 && year % 100 != 0 || year % 400 == 0)
            max = 29;
    }
    if (day > max)
        return (false);
    //std::cout << year << " " << month << " " << day << " " << value << "\n";
    //std::cout << satoshiValue << "\n";
    satoshiNakamoto(&satoshiValue[0], value);
    db_[year * 10000 + month * 100 + day] = std::atol(satoshiValue);
    return (true);
}

bool BitcoinExchange::test(std::string& line)
{
    if (line.size() < 14)
        return (false);
    if (!std::isdigit(line[0]))
        return (false);
    if (!std::isdigit(line[1]))
        return (false);
    if (!std::isdigit(line[2]))
        return (false);
    if (!std::isdigit(line[3]))
        return (false);
    if (line[4] != '-')
        return (false);
    if (!std::isdigit(line[5]))
        return (false);
    if (!std::isdigit(line[6]))
        return (false);
    if (line[7] != '-')
        return (false);
    if (!std::isdigit(line[8]))
        return (false);
    if (!std::isdigit(line[9]))
        return (false);
    if (line[10] != ' ')
        return (false);
    if (line[11] != '|')
        return (false);
    if (line[12] != ' ')
        return (false);
    if (!std::isdigit(line[13]))
        return (false);
    return (true);
}

void BitcoinExchange::doit(const char *file)
{
    std::ifstream   inf;
    std::string     line;

    
    if (!file)
    {
        std::cerr << "ERROR: infile\n";
        return ;
    }
    inf.open(file);
    if (!inf)
    {
        std::cerr << "ERROR: infile\n";
        return ;
    }
    std::getline(inf, line);
    while (std::getline(inf, line))
    {
        //std::cout << line << "\n";
        if (!BitcoinExchange::test(line))
            continue ;
        if (!BitcoinExchange::test2(line))
            continue ;
        
    }
    return ;
}