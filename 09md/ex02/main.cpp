# include "PmergeMe.hpp"
# include <iostream>

int main(int ac, char *av[])
{
    if (ac == 1)
    {
        std::cerr << "Error: No input.\n";
        return (1);
    }
    PmergeMe a;
    try
    {
        a.run(ac, av);
    }
    catch (std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }
	return (42);
}

