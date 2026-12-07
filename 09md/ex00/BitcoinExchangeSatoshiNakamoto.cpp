#include "BitcoinExchange.hpp"
#include <iostream>

//TODO leading 000 reinrechnen un type von pos
// 
// std::string::size_type pos = value.find("-");

bool BitcoinExchange::satoshiNakamoto(char *dest, std::string& ori)
{
    int i = 0;
    int j = 1;
    int null = 0;
    while (ori[null] == '0')
        null++;
    std::string src = ori.substr(null);
    std::string::size_type spos = src.find(".");
    if (spos == std::string::npos)
    {
        while (src[i])
            i++;
        if (i > 4)
        {
            std::cout << "ERROR: too large a number.\n";
            return (false);
        }
        while (i - j >= 0)
        {
            dest[4 - j] = src[i - j];
            j++;
        }
    }
    else
    {
        int pos = 0;
        while (src[pos] != '.')
            pos++;
        if (pos > 4)
        {
            std::cout << "ERROR: too large a number.\n";
            return (false);
        }
        while (src[pos + i])
            i++;
        if (i > 9)
        {
            std::cout << "ERROR: Not a valid Satoshi-Value!\n";
            return (false);
        }
        i = 0;
        while (pos - j >= 0)
        {
            dest[4 - j] = src[pos - j];
            j++;
        }
        i = 1;
        while (src[pos + i])
        {
            dest[3 + i] = src[pos + i];
            i++;
        }
    }
    if (!isValidFloat(src.c_str()))
    {
        std::cout << "ERROR: Not a valid Float!\n";
        return (false);
    }
    return (true);
}
