//
// Created by ahmed on 10/18/26.
//

#ifndef CROSSOVER_MULTIPOINTCROSSOVER_H
#define CROSSOVER_MULTIPOINTCROSSOVER_H
#include <set>
#include "../CrossoverStrategy.h"

template <typename T>
class MultiPointCrossover : public CrossoverStrategy<T> {
    int r;
    std::set<int> generatePosition(int l, int r1);

public:
    explicit MultiPointCrossover(int r);
    std::vector<Chromosome<T>> makeCrossover(const Chromosome<T>& p1,const Chromosome<T>& p2) override;
};

#endif // CROSSOVER_MULTIPOINTCROSSOVER_H