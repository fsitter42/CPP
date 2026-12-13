#include "PmergeMe.hpp"

PmergeMe::PmergeMe(void) {}
PmergeMe::PmergeMe(const PmergeMe& other) 
{
    *this = other;
}
PmergeMe& PmergeMe::operator=(const PmergeMe& other)
{
    if (this != &other)
    {
        this->v_ = other.v_;
        this->d_ = other .d_;
    }
    return (*this);
}
PmergeMe::~PmergeMe(void) {}

tBlockLayout makeLayout(std::size_t vec_size, std::size_t block_size)
{
    tBlockLayout lay;

    lay.block_size = block_size;
    lay.pair_size = block_size * 2;
    lay.num_blocks = vec_size / block_size;
    lay.num_pairs = lay.num_blocks / 2;
    lay.pairs_end = lay.num_pairs * lay.pair_size;
    lay.aligned_end = lay.num_blocks * block_size;
    lay.total_b = (lay.num_blocks + 1) / 2;
    return (lay);
}
