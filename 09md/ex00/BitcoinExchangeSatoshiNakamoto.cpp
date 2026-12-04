#include "BitcoinExchange.hpp"
#include <iostream>

bool BitcoinExchange::satoshiNakamoto(char *dest, std::string& src)
{
    int i = 0;
    int j = 1;
    if (!isValidFloat(src.c_str()))
    {
        std::cerr << "ERROR: Not a valid Float!\n"; //TODO number to big bei mehr als 8 stellen vl einfach runter stellen
        return (false);
    }
    int pos = src.find('.');
    if (pos == -1)
    {
        while (src[i])
            i++;
        if (i > 4)
        {
            std::cerr << "ERROR: too large a number.\n";
            return (false);
        }
        //std::cout << i << " LEN\t";
        while (i - j >= 0)
        {
            dest[4 - j] = src[i - j];
            j++;
        }
        // substr machen und atoi und wenn groesser 1000 dann raus
        //if (src[0] != '0' || src[0] != '1')
    }
    else
    {
        //std::cout << pos << "\t";
        if (pos > 4)
        {
            std::cerr << "ERROR: too large a number.\n";
            return (false);
        }
        while (src[pos + i])
            i++;
        if (i > 9)
        {
            std::cerr << "ERROR: Not a valid Satoshi-Value!\n";
            return (false);
        }
        i = 0;
        while (src[i]) //weg
            i++;
        //std::cout << i << "\tLEN\t";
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
    //std::cout << dest << "\t";
    //std::cout << src << "\n";
    //std::cout << pos << " NPOS\n";
    return (true);
}