#include <iostream>
#include <random>
#include <vector>
#include "MultiPointCrossover.h"

#include <set>
using namespace std;

namespace {
    random_device rd;
    mt19937 gen(rd());
}

template <typename T>
MultiPointCrossover<T>::MultiPointCrossover(int r) : r(r) {
    if (r < 1) {
        throw invalid_argument("r must be >= 1");
    }
}

template <typename T>
set<int> MultiPointCrossover<T>::generatePosition(int l, int r1) {
    set<int> positions;
    uniform_int_distribution<int> dist(1, l - 1);

    while (r1 != 0) {
        int pos = dist(gen);
        if (positions.insert(pos).second) {
            r1--;
        }
    }
    return positions;
}

template <typename T>
vector<Chromosome<T>> MultiPointCrossover<T>::makeCrossover(const Chromosome<T>& p1,const Chromosome<T>& p2) {
    if (p1.size() != p2.size()) {
        throw invalid_argument("Both parents must have the same size");
    }

    if (p1.empty() || p2.empty()) {
        throw invalid_argument("Parents can not be empty");
    }

    if (r >= p1.size()) {
        throw invalid_argument("Invalid number of crossover point( r must be in range 1 - (l-1) ) ");
    }


    set<int> positions = generatePosition(p1.size(), r);
    vector<Chromosome<T>> result;
    Chromosome<T> parent1 = p1;
    Chromosome<T> parent2 = p2;

    for (int i = 0; i < 2; i++) {
        vector<T> child;

        bool replaced = false;
        for (int j = 0; j < parent1.size(); j++) {
            if (positions.find(j) != positions.end()) {
                replaced = !replaced;
            }
            if (!replaced) {
                child.push_back(parent1.get_genes()[j]);
            } else {
                child.push_back(parent2.get_genes()[j]);
            }
        }
        result.push_back(Chromosome<T>(child));
        swap(parent1, parent2);
    }
    return result;
}

template class MultiPointCrossover<int>;
template class MultiPointCrossover<bool>;
template class MultiPointCrossover<double>;