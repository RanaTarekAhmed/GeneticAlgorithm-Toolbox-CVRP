//
// Created by ahmed on 10/19/26.
//

#include "OrderCrossover.h"
#include <iostream>
#include <random>
#include <vector>

#include <set>
using namespace std;

namespace {
    random_device rd;
    mt19937 gen(rd());
}

pair<int, int> OrderCrossover::generatePosition(int l) {
    uniform_int_distribution<int> dist(0, l - 1);

    int pos1 = dist(gen);
    int pos2 = dist(gen);

    while (pos1 == pos2 || (pos1 == 0 && pos2 == l-1) || (pos2 == 0 && pos1 == l-1)) {
        pos2 = dist(gen);
        pos1 = dist(gen);
    }

    if (pos2 < pos1) {
        swap(pos1, pos2);
    }

    return make_pair(pos1, pos2);
}

vector<vector<int> > OrderCrossover::makeCrossover(vector<int> p1, vector<int> p2) {
    if (p1.size() != p2.size()) {
        throw invalid_argument("Both parents must have the same size");
    }

    if (p1.size() < 2 ) {
        throw invalid_argument("Chromosomes must have at least two elements");
    }
    pair<int, int> positions = generatePosition(p1.size());
    vector<vector<int> > result;

    for (int i = 0; i < 2; i++) {
        vector<int> child(p1.size());

        set<int> s;
        // put the same window from parent to child
        for (int j = positions.first; j <= positions.second; j++) {
            child[j] = p1[j];
            s.insert(p1[j]);
        }

        int j = (positions.second + 1) % p2.size();
        int k = j;

        while (s.size() < p2.size()) {
            if (!s.contains(p2[j])) {

                child[k] = p2[j];
                s.insert(p2[j]);
                k = (k+1) % child.size();

            }

            j = (j+1) % p2.size();
        }
        result.push_back(child);
        swap(p1, p2);
    }
    return result;
}
