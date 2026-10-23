#ifndef GENETICALGORITHM_TOOLBOX_CHROMOSOME_H
#define GENETICALGORITHM_TOOLBOX_CHROMOSOME_H

#pragma once
using namespace std;
#include <vector>

template <typename T>
class Chromosome {
    vector<T> genes;
    double fitness = 0.0;
public:
    Chromosome() = default;

    Chromosome(const vector<T>& genes)
        : genes(genes) {}

    const vector<T>& get_genes() const {
        return genes;
    }

    vector<T>& get_genes() {
        return genes;
    }

    int size() const {
        return genes.size();
    }

    bool empty() const {
        return genes.empty();
    }

    double get_fitness() const {
        return fitness;
    }

    void set_fitness(double value) {
        fitness = value;
    }

    bool operator==(const Chromosome<T>& other) const
    {
        return genes == other.genes;
    }
};

#endif //GENETICALGORITHM_TOOLBOX_CHROMOSOME_H