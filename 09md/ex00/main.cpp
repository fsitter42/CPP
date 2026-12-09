# include "BitcoinExchange.hpp"
#include <iostream>

int main(int ac, char *av[])
{
    if (ac != 2)
    {
        std::cout << "ERROR: ./btc *filename*\n";
        return (1);
    }
    return (BitcoinExchange::run(av[1]));
}

