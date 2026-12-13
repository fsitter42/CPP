#ifndef PMERGEME_HPP
# define PMERGEME_HPP

#ifndef DEBUG
# define DEBUG 0
#endif

#include <vector>
#include <deque>
#include <iostream> //TODO delte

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

typedef struct sBlockLayout
{
    std::size_t block_size;
    std::size_t pair_size;
    std::size_t num_blocks;
    std::size_t num_pairs;
    std::size_t pairs_end;
    std::size_t aligned_end;
    std::size_t total_b;
}   tBlockLayout;

typedef struct sJacobsthalState
{
    std::size_t prev;
    std::size_t curr;
    std::size_t next;
    std::size_t top;
}   tJacobsthalState;

typedef struct sSearchBounds
{
    std::size_t low;
    std::size_t high;
    std::size_t mid;
}   tSearchBounds;

tBlockLayout makeLayout(std::size_t size, std::size_t block_size);

#endif // !PMERGEME_HPP
