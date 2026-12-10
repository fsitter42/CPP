#include "RPN.hpp"
#include <iostream>

int main(int ac, char *av[])
{
    (void) ac;
    try
    {
        std::cout << RPN::calc(av[1]) << std::endl;
    }
    catch (std::exception& e)
    {
        std::cerr << e.what() << "\n";
    }
	return (0);
}

