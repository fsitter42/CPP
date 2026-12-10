#include "PmergeMe.hpp"
#include <iostream>
#include <string>
#include <cerrno>
#include <climits>
#include <cstdlib>
#include <stdexcept>
#include <sys/time.h>
#include <iomanip>

#include <unistd.h> // TODO delete

static void validateInput(char **av);
static long toLong(const char *s);
static double calcTimeUs(const timeval&, const timeval&);

void PmergeMe::run(int ac, char **av)
{
    struct timeval  start;
    struct timeval  end;
    double          tVec;
    double          tDeq;

    validateInput(av);
    gettimeofday(&start, NULL);
    this->fillVector(ac - 1, av);
    // this->sortVector();
    gettimeofday(&end, NULL);
    tVec = calcTimeUs(start, end);

    gettimeofday(&start, NULL);
    this->fillDeque(av);
    // this->sortDeque();
    gettimeofday(&end, NULL);
    tDeq = calcTimeUs(start, end);

    this->print(ac - 1, av, tVec, tDeq);
}

static void validateInput(char **av)
{
    std::string             s;
    std::string::size_type  pos;
    long                    num;

    for (int i = 1; av[i]; ++i)
    {
        s.assign(av[i]);
        pos = s.find_first_not_of("1234567890");
        if (pos != s.npos)
        {
            throw std::runtime_error("Error: Input invalid.");
        }
        errno = 0;
        num = toLong(av[i]);
        if (errno != 0 || num > INT_MAX || num == 0)
            throw std::runtime_error("Error: Input invalid.");
    }
}

static long toLong(const char *s)
{
    long    num;

    num = std::strtol(s, NULL, 10);
    return (num);
}

static double calcTimeUs(const timeval& start, const timeval& end)
{
    return ((end.tv_sec - start.tv_sec) * 1000000.0 + (end.tv_usec - start.tv_usec));
}

void PmergeMe::fillVector(int size, char **av)
{
    this->v_.clear();
    this->v_.reserve(size);
    for (int i = 1; av[i]; ++i)
        this->v_.push_back(static_cast<int>(toLong(av[i])));
}

void PmergeMe::fillDeque(char **av)
{
    this->d_.clear();
    for (int i = 1; av[i]; ++i)
        this->d_.push_back(static_cast<int>(toLong(av[i])));
}

void PmergeMe::print(int size, char **av, double tVec, double tDeq) const
{
    std::cout << std::fixed << std::setprecision(5);
    std::cout << "Before:\t";
    for (int i = 1; av[i]; ++i)
    {
        if (i != 1)
            std::cout << " ";
        std::cout << av[i];
    }
    std::cout << "\nAfter:\t";
    for (std::vector<int>::const_iterator it = this->v_.begin(); it != this->v_.end(); ++it)
    {
        if (it != this->v_.begin())
            std::cout << " ";
        std::cout << *it;
    }
    std::cout << "\nTime to process a range of " << size << " elements with std::vector : " << tVec << " us";
    std::cout << "\nTime to process a range of " << size << " elements with std::deque : " << tDeq << " us";
    std::cout << std::endl;
}


/* TODO loeschen
    std::ios_base::fmtflags oldFlags = std::cout.flags();
    std::streamsize         oldPrec  = std::cout.precision();
    // ... Ausgabe mit fixed/setprecision ...
    std::cout.flags(oldFlags);
    std::cout.precision(oldPrec);
 */