#include "PmergeMe.hpp"
#include <deque>
#include <vector>
#include <stdexcept>
#include <algorithm>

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

std::vector<int> insertOrder(int size) { 
    size++; // as my pend starts from b2
	int prev = 1;
	int curr = 3;
	std::vector<int> res;
	while(prev < size) {
        int upper = std::min(curr, size);

		for(int i = upper; i > prev; --i) // (b3, b2, b5, b4) -> indexes (1, 0, 3, 2)
			res.push_back(i - 2); 
		
		int next = curr + prev * 2;
		prev = curr;
		curr = next;
	}
	return res; 
}

void binaryInsert(std::vector<int> &chain, const std::vector<int> &pend, int elSize) {
    if (pend.empty()) 
        throw std::invalid_argument("Empty pend in binaryInsert");

    // elSize = 2
    // pend[0] == b2
    // pend [ (1,8) (6,10) ]
    std::vector<int> io = insertOrder(pend.size()); // (1, 0)

    for(std::vector<int>::const_iterator it = io.cbegin(); it != io.cend(); ++it) { 
        int curr = pend[(*it + 1) * elSize - 1];

        for(int j = elSize + (*it) * elSize - 1; j >= elSize - 1; j -= elSize) {
            // index of the
            // main chain -> [b1,a1,a2,a3] 
            // main chain -> [b1,a1,b2,a2,a3] 
            // main chain -> [b1,a1] 
        }

    }
}

void pairVec(std::vector<int> &vec, size_t size) {
    size_t nPairs = static_cast<int>(vec.size() / size);
    if (nPairs < 2)
        return;

    size_t gap = size / 2;
    for (size_t start = 0; start + size <= vec.size(); start += size) {
        if (vec[start + gap - 1] > vec[start + size - 1])
            std::swap_ranges(vec.begin() + start, vec.begin() + start + gap,
                             vec.begin() + start + gap);
    }

    pairVec(vec, size * 2);

    // there's no unpaired element to initiate pend
    /* CASES:
        - pair_size=4; v=[ (1,3,2,9) ] -> no action
        - pair_size=4; v=[ (1,3,2,9), 4 ] -> no action
    */
    bool hasStrag = vec.size() % size;
    if (nPairs < 1 || (nPairs == 1 && (!hasStrag || (hasStrag && (vec.size() % size < gap)))))
        return;

    // build lists from pairs
    // how to keep track of a / b division
    // how to isolate last element + leftover
    std::vector<int> main; // B1 and rest of A -s
    std::vector<int> pend; // rest of B -s

    // push the first pair (b1,a1)
    /* CASES:
        - pair_size=4; v=[(1,3,2,9), 4]
        - pair_size=4; v=[(1,3,2,9), (4,7)]
        - pair_size=4; v=[(1,3,2,9), (4,7,5,8), (6,11), 10]

        - pair_size=4; v=[(1,3,2,9), (4,7,5,8)]
        - pair_size=2; v=[ (1,3), (2,9) ] -> main=[1,3,9]; pend=[2]
    */

    main.insert(main.begin(), vec.begin(), vec.begin() + size);
    size_t start;
    for (start = size; start + size <= vec.size(); start += size) {
        pend.insert(pend.begin(), vec.begin() + start, vec.begin() + start + gap);
        main.insert(main.begin(), vec.begin() + start + gap, vec.begin() + start + size);
    }
    if (start + gap <= vec.size()) // add leftover member
        pend.insert(pend.begin(), vec.begin() + start, vec.begin() + start + gap);
    
    // Jacobsthal sequence(JS) per number of pairs + additional b there might be
    // insert B -s to main according to JS
    // leftovers inserted to the end of the main after pend has been inserted
    
	size_t pendSize = pend.size() / size;
	if(pendSize <= 0)
		throw std::logic_error("pendSize <= 0");
    else if(pendSize == 1){
        // insert first pending directly
        return ;
    }
    // insert with order indexes (1, 0, 3, 2)
	std::vector<int> io = insertOrder(pendSize);


    vec = main;
}

void PmergeMe::sortVec() {
    /*
     * Pairing function
     * Recursive sorting function
     * Insertion function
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
