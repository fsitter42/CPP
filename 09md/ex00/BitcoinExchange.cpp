#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <iomanip>

//std::map<int, long> BitcoinExchange::db_;

bool BitcoinExchange::test2(std::string& line)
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
        std::cerr << "ERROR: bad input => " << line << "\n";
        return (false);
    }
    max = dayInMonth[month - 1];
    if (month == 2)
    {
        if (year % 4 == 0 && year % 100 != 0 || year % 400 == 0)
            max = 29;
    }
    if (day > max)
    {
        std::cerr << "ERROR: bad input => " << line << "\n";
        return (false);
    }
    //std::cout << year << " " << month << " " << day << " " << value << "\n";
    //std::cout << satoshiValue << "\n";
    if (!satoshiNakamoto(&satoshiValue[0], value))
        return (false);
    satoshi = std::atol(satoshiValue);
    if (satoshi > 100000000000)
    {
        std::cerr << "ERROR: too large a number.\n";
        return (false);
    }
    date = year * 10000 + month * 100 + day;
    //hier habe ich date und satoshi da gehoert nichts in die db sondern in die db gehoert aus dem csv und dann gesucht
    //db_[date] = satoshi; statt dem hier suchen durch das im init bespielte map iterieren und dann satoshi * price in dollar
    // HERE I AM .... aber bevor ich rechnen kann muss ich init schreiben und dann hier errechnen und in cout einfuegen
    

    std::map<int, float>::iterator it = db_.lower_bound(date);
    //std::map<int, float>::iterator it2 = db_.upper_bound(date);
    //std::cout << db_.begin()->first << "\t";
    if (it != db_.begin() || it == db_.begin() && it->first == date)
    {
        if (it->first > date)
            it--;
        //std::cout << it->first << " " << it->second << std::endl;
        std::cout << line.substr(0, 10) << " => " << static_cast<double>(satoshi) / 100000000 << " = " << static_cast<double>(satoshi) / 100000000 * it->second << std::endl;

    }
    //else if (it == db_.begin() && it->first == date)
    //{
    //    std::cout << line.substr(0, 10) << " => " << static_cast<double>(satoshi) / 100000000 << " = " << static_cast<double>(satoshi) / 100000000 * it->second << std::endl;
    //}
    else
        std::cerr << "ERROR: No price data.\n";
    //if (it2 != db_.begin())
        //{
        //it2--;
        //std::cout << it2->first << " " << it2->second << std::endl;
        //}
    //std::cout << std::setprecision(8) << line.substr(0, 10) << " => " << static_cast<double>(satoshi) / 100000000 << " = " << static_cast<double>(satoshi) / 100000000 * it->second << std::endl;
    return (true);
}

static bool test(std::string& line)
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

    inf.open(file);
    if (!inf)
    {
        std::cerr << "ERROR: could not open file.\n";
        return ;
    }
    std::getline(inf, line);
    while (std::getline(inf, line))
    {
        //std::cout << line << "\n";
        if (!test(line))
        {
            std::cerr << "ERROR: bad input => " << line << "\n";
            //hier koennte man untescheiden bei negativen zahlen TODO
            continue ;
        }
        if (!BitcoinExchange::test2(line))
        {
            //std::cerr << "ERROR: bad input => " << line << "\n"; baruche ned hier meldet alles selbst
            continue ;
        }
    }
    return ;
}