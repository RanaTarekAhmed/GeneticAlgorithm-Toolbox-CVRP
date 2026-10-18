#include <iostream>
#include <random>
#include <vector>
#include "MultiPointCrossover.h"

#include <set>
using namespace std;

random_device rd;
mt19937 gen(rd());

vector<vector<int> > multiPointCrossover(vector<vector<int> > representaion, double pc, int r1) {
    vector<vector<int> > result;

    for (int i = 0; i + 1 < representaion.size(); i += 2) {
        uniform_real_distribution<double> dist2(0.0, 1.0);

        double r2 = dist2(gen);

        if (r2 <= pc) {
            int l = representaion[0].size();
            set<int> positions = generatePosition(l, r1);

            auto p1 = representaion[i];
            auto p2 = representaion[i + 1];


            vector<int> child1 = makeCrossover(p1, p2, positions);
            vector<int> child2 = makeCrossover(p2, p1, positions);

            result.push_back(child1);
            result.push_back(child2);
        }
        else {
            result.push_back(representaion[i]);
            result.push_back(representaion[i+1]);

        }


    }

    if (representaion.size() % 2 == 1) {
        result.push_back(representaion.back());
    }


    return result;
}


set<int> generatePosition(int l, int r1) {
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

vector<int> makeCrossover(vector<int> p1, vector<int> p2, set<int> positions) {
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
    return child;
}
