#ifndef PMERGEME_HPP
# define PMERGEME_HPP

#ifndef DEBUG
# define DEBUG 0
#endif

#include <vector>
#include <deque>

class PmergeMe
{
    public:
        // OCF
        PmergeMe(void);
        PmergeMe(const PmergeMe& other);
        PmergeMe& operator=(const PmergeMe& other);
        ~PmergeMe(void);

        // methods
        void run(int ac, char **av);
    private:
        // attributes
        std::vector<int>    v_;
        std::deque<int>     d_;
        // methods
        //void validateInput(char **av); gehoert in PmergeMeRun.cpp static
        
        void fillVector(int size, char **av);
        void sortVector(void);
        
        void fillDeque(char **av);
        void sortDeque(void);
        
        void print(int size, char **av, double tVec, double tDeq) const;
        void test(void) const;
};

#endif // !PMERGEME_HPP
