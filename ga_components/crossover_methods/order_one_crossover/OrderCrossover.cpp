//
// Created by ahmed on 10/19/26.
//

#include "OrderCrossover.h"
#include <iostream>
#include <random>
#include <vector>
#include <bits/stdc++.h>
#include <set>
using namespace std;

namespace {
    random_device rd;
    mt19937 gen(rd());
}

template <typename T>
pair<int, int> OrderCrossover<T>::generatePosition(int l) {
    uniform_int_distribution<int> dist(0, l - 1);

    int pos1 = dist(gen);
    int pos2 = dist(gen);

    while (pos1 == pos2 || (pos1 == 0 && pos2 == l - 1) || (pos2 == 0 && pos1 == l - 1)) {
        pos2 = dist(gen);
        pos1 = dist(gen);
    }

    if (pos2 < pos1) {
        swap(pos1, pos2);
    }

    return make_pair(pos1, pos2);
}

template <typename T>
vector<Chromosome<T>> OrderCrossover<T>::makeCrossover(const Chromosome<T>& p1,const Chromosome<T>& p2) {
    if (p1.size() != p2.size()) {
        throw invalid_argument("Both parents must have the same size");
    }

    if (p1.size() < 2 ) {
        throw invalid_argument("Chromosomes must have at least two elements");
    }
    pair<int, int> positions = generatePosition(p1.size());
    vector<Chromosome<T>> result;
    Chromosome<T> parent1 = p1;
    Chromosome<T> parent2 = p2;

    for (int i = 0; i < 2; i++) {
        vector<T> child(parent1.size());

        set<T> s;
        // Put the same window from parent to child
        for (int j = positions.first; j <= positions.second; j++) {
            child[j] = parent1.get_genes()[j];
            s.insert(parent1.get_genes()[j]);
        }

        int j = (positions.second + 1) % parent2.size();
        int k = j;

        while (s.size() < parent2.size()) {
            if (!s.contains(parent2.get_genes()[j])) {
                child[k] = parent2.get_genes()[j];
                s.insert(parent2.get_genes()[j]);
                k = (k + 1) % child.size();
            }

            j = (j + 1) % parent2.size();
        }
        result.push_back(Chromosome<T>(child));
        swap(parent1, parent2);
    }
    return result;
}

template class OrderCrossover<int>;
template class OrderCrossover<bool>;
template class OrderCrossover<double>;