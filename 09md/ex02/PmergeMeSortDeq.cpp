#include "PmergeMe.hpp"
#include <algorithm>
#include <cstddef>
#include <deque>

static std::size_t fordJinDeq(std::deque<int>& d);
static void fordJoutDeq(std::deque<int>& d, std::size_t block_size);

void PmergeMe::sortDeque(void)
{
    fordJoutDeq(this->d_, fordJinDeq(this->d_));
}

static std::size_t fordJinDeq(std::deque<int>& d)
{
    tBlockLayout lay;
    std::size_t i;
    std::size_t left;
    std::size_t right;

    lay.block_size = 1;
    while (lay.block_size * 2 <= d.size())
    {
        lay = makeLayout(d.size(), lay.block_size);
        for (i = 0; i < lay.pairs_end; i += lay.pair_size)
        {
            left = i + lay.block_size - 1;
            right = i + lay.pair_size - 1;
            if (d[left] > d[right])
            {
                std::swap_ranges(d.begin() + i, d.begin() + i + lay.block_size, d.begin() + i + lay.block_size);
            }
        }
        lay.block_size = lay.pair_size;
    }
    return (lay.block_size);
}

static void fordJoutDeq(std::deque<int>& d, std::size_t block_size)
{
    std::deque<int>             main;
    std::vector<std::size_t>    a_pos;
    std::deque<int>::iterator   b_first;
    tBlockLayout                 lay;
    tJacobsthalState             jac;
    tSearchBounds                bounds;
    std::size_t                 k;
    std::size_t                 j;
    int                         target;
    int                         mid_val;

    a_pos.reserve(d.size() / 2 + 1);
    while (block_size > 1)
    {
        block_size /= 2;
        main.clear();
        lay = makeLayout(d.size(), block_size);
        main.insert(main.end(), d.begin(), d.begin() + lay.block_size);
        a_pos.resize(lay.num_pairs + 1);
        for (k = 1; k <= lay.num_pairs; ++k)
        {
            j = 2 * (k - 1) + 1;
            main.insert(main.end(), d.begin() + j * lay.block_size, d.begin() + (j + 1) * lay.block_size);
            a_pos[k] = k;
        }
        jac.prev = 1;
        jac.curr = 3;
        while (jac.prev < lay.total_b)
        {
            jac.top = (jac.curr < lay.total_b) ? jac.curr : lay.total_b;
            for (k = jac.top; k > jac.prev; --k)
            {
                j = 2 * (k - 1);
                b_first = d.begin() + j * lay.block_size;
                target = *(b_first + lay.block_size - 1);
                bounds.low = 0;
                bounds.high = (k <= lay.num_pairs) ? a_pos[k] : (main.size() / lay.block_size);
                while (bounds.low < bounds.high)
                {
                    bounds.mid = bounds.low + (bounds.high - bounds.low) / 2;
                    mid_val = main[(bounds.mid + 1) * lay.block_size - 1];
                    if (mid_val < target)
                        bounds.low = bounds.mid + 1;
                    else
                        bounds.high = bounds.mid;
                }
                main.insert(main.begin() + bounds.low * lay.block_size, b_first, b_first + lay.block_size);
                for (j = 1; j <= lay.num_pairs; ++j)
                {
                    if (a_pos[j] >= bounds.low)
                        ++a_pos[j];
                }
            }
            jac.next = jac.curr + 2 * jac.prev;
            jac.prev = jac.curr;
            jac.curr = jac.next;
        }
        main.insert(main.end(), d.begin() + lay.aligned_end, d.end());
        d.swap(main);
    }
}
