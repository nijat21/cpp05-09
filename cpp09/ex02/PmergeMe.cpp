#include "PmergeMe.hpp"
#include <deque>
#include <vector>

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(std::vector<int> vec) {
    vecInp = vec;
}

PmergeMe::PmergeMe(std::deque<int> deq) {
    deqInp = deq;
}

PmergeMe::PmergeMe(const PmergeMe &src) {
    *this = src;
}

PmergeMe &PmergeMe::operator=(const PmergeMe &rhs) {
    if (this != &rhs) {
        vecInp = rhs.vecInp;
        deqInp = rhs.deqInp;
    }
    return *this;
}

PmergeMe::~PmergeMe() {}

void insertVec() {}

bool vecSorted(const std::vector<int> &vec) {
    for (int i = 0; i < vec.size() - 1; i++) {
        if (vec[i] > vec[i + 1])
            return false;
    }
    return true;
}

void insertLeftover(std::vector<int> &vec, int lf) {
    for (size_t i = 0; i < vec.size(); i++) {
        if (lf < vec[i])
            vec.insert(vec.begin(), lf);
        else if (vec[i] < lf && lf < vec[i + 1])
            vec.insert(vec.begin() + i, lf);
        else
            vec.push_back(lf);
    }
}

void pairVec(std::vector<int> &vec) {
    if (vec.size() < 2)
        return;

    bool hasStraggler = vec.size() % 2;
    int straggler = hasStraggler ? vec.back() : 0;
    std::vector<std::pair<int, int> > pairs;
    for (size_t i = 0; i + 1 < vec.size(); i += 2) {
        std::pair<int, int> newP = (vec[i] < vec[i + 1]) ? std::make_pair(vec[i], vec[i + 1])
                                                         : std::make_pair(vec[i + 1], vec[i]);
        pairs.push_back(newP);
    }

    std::vector<int> win;
    for (std::vector<std::pair<int, int> >::iterator it = pairs.begin(); it != pairs.end(); ++it)
        win.push_back(it->second);

    pairVec(win);

    std::vector<bool> used(pairs.size(), false);
    std::vector<int> pend;
    for (size_t i = 0; i < pairs.size(); i++) {
        for (size_t j = 0; j < win.size(); j++) {
            if (!used[i] && win[j] == pairs[i].second) {
                used[i] = true;
                pend.push_back(pairs[i].first);
                break;
            }
        }
    }
    if (hasStraggler)
        pend.push_back(straggler);

    std::vector<int> chain = win;
    chain.insert(chain.begin(), pend[0]);
}

void PmergeMe::sortVec() {
    /*
     * Pairing function: Takes the input vector and creates smaller and larger vectors (plus handles
     * an odd leftover element).
     *
     * Recursive sorting function: Recursively sorts the larger elements
     * while preserving their association with the smaller elements.
     *
     * Insertion function: Inserts the
     * pending smaller elements into the sorted main chain using binary search and Jacobsthal
     * ordering.
     */
    if (vecInp.size() <= 1)
        return;
    if (vecInp.size() == 2) {
        if (vecInp[0] > vecInp[1])
            std::swap(vecInp[0], vecInp[1]);
        return;
    }
    // std::vector<int> sm;
    // std::vector<int> lg;
    // recSort();
}
