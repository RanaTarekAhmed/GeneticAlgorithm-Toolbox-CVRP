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

MultiPointCrossover::MultiPointCrossover(int r) : r(r) {
    if (r < 1) {
        throw invalid_argument("r must be >= 1");
    }
}


set<int> MultiPointCrossover::generatePosition(int l, int r1) {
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

vector<vector<int> > MultiPointCrossover::makeCrossover(vector<int> p1, vector<int> p2) {
    if (p1.size() != p2.size()) {
        throw invalid_argument("Both parents must have the same size");
    }

    if (r >= p1.size()) {
        throw invalid_argument("Invalid number of crossover point( r must be in range 1 - (l-1) ) ");
    }

    if (p1.empty() || p2.empty()) {
        throw invalid_argument("Parents can not be empty");
    }

    std::set<int> positions = generatePosition(p1.size(), r);
    vector<vector<int> > result;

    for (int i = 0; i < 2; i++) {
        vector<int> child;

        bool replaced = false;
        for (int j = 0; j < p1.size(); j++) {
            if (positions.find(j) != positions.end()) {
                replaced = !replaced;
            }
            if (!replaced) {
                child.push_back(p1[j]);
            } else {
                child.push_back(p2[j]);
            }
        }
        swap(p1, p2);
        result.push_back(child);
    }
    return result;
}
