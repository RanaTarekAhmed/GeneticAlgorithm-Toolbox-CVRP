//
// Created by ahmed on 10/19/26.
//

#ifndef CROSSOVER_CROSSOVERSTRATEGY_H
#define CROSSOVER_CROSSOVERSTRATEGY_H

#include "../chromosome_representation_methods/Chromosome.h"
#include <vector>

template <typename T>
class CrossoverStrategy {
public:
    virtual std::vector<Chromosome<T>> makeCrossover(const Chromosome<T>& p1,const Chromosome<T>& p2) = 0;

    virtual ~CrossoverStrategy() = default;
};

#endif // CROSSOVER_CROSSOVERSTRATEGY_H