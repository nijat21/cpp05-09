#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <deque>
#include <vector>

class PmergeMe {
  public:
    PmergeMe();
    PmergeMe(std::vector<int> vec);
    PmergeMe(std::deque<int> deq);
    PmergeMe(const PmergeMe &src);
    PmergeMe &operator=(const PmergeMe &rhs);
    ~PmergeMe();

    static size_t comps;

    void sortVec();
    // void sortDeq();

  private:
    std::vector<int> vecInp;
    std::deque<int> deqInp;
};

#endif