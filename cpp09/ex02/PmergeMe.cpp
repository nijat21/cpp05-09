#include "PmergeMe.hpp"
#include <deque>
#include <vector>

size_t comps = 0;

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

/* void pairVec(std::vector<int> &vec) {
    if (vec.size() < 2)
        return;

    bool hasStrag = vec.size() % 2;
    int strag = hasStrag ? vec.back() : 0;
    std::vector<std::pair<int, int> > pairs;
    for (size_t i = 0; i + 1 < vec.size(); i += 2) {
        std::pair<int, int> newP = (vec[i] < vec[i + 1]) ? std::make_pair(vec[i], vec[i + 1])
                                                         : std::make_pair(vec[i + 1], vec[i]);
        pairs.push_back(newP);
    }

    std::vector<int> winners;
    for (std::vector<std::pair<int, int> >::iterator it = pairs.begin(); it != pairs.end(); ++it)
        winners.push_back(it->second);

    pairVec(winners);

    std::vector<bool> used(pairs.size(), false);
    std::vector<int> pend;
    for (size_t i = 0; i < pairs.size(); i++) {
        for (size_t j = 0; j < winners.size(); j++) {
            if (!used[i] && winners[j] == pairs[i].second) {
                used[i] = true;
                pend.push_back(pairs[i].first);
                break;
            }
        }
    }
    if (hasStrag)
        pend.push_back(strag);

    std::vector<int> chain = winners;
    chain.insert(chain.begin(), pend[0]);
} */

/*
    recurse on a vector of indices (or iterators) into the original data, comparing data[idx].
    Each winner index maps to its loser index in a side table.
    The type stays std::vector<size_t> at every level.
    // void pairPairVec(std::vector<std::pair<int, int> > pair) {}
*/

// void insertBinVec() {}
// void insertJacVec(std::vector<int> &chain, const std::vector<int> &pend) {
//     if (pend.empty())
//         return;
// }

void pairVec(std::vector<int> &vec, size_t size) {
    if (vec.size() < 2)
        return;

    bool hasStrag = vec.size() % 2;
    int strag = hasStrag ? vec.back() : 0;
    std::vector<std::pair<int, int> > pairs;
    size_t gap = size - 1;
    for (size_t i = gap - 1; i + gap < vec.size(); i += size) {
        // straggler
        // if(!vec[i + ])

        if (vec[i] < vec[i + gap]) {
            // swap all chars from current to i - gap index inclusively
            // (15 vs 6) -> swap(vec[i], vec[i + gap]) -> swap(vec[0], vec[1]);
            // (6,15) vs (8,16) -> swap(vec[i], vec[i + gap]) -> swap(vec[1], vec[3]);

            // copy the whole pair element
            for (int j = i - gap; j <= i; j++) {
                std::swap(vec[j], vec[j + gap]);
            }
        }
    }

    pairVec(vec, size * 2);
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
