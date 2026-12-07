# include "BitcoinExchange.hpp"
#include <iostream>

int main(int ac, char *av[])
{
    if (ac != 2)
    {
        std::cout << "ERROR: ./btc *filename*\n";
        return (1);
    }
    BitcoinExchange::run(av[1]);
    //BitcoinExchange::doit(av[1]);
	return (42);
}

