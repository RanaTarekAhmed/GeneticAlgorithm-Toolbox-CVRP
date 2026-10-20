//
// Created by ahmed on 10/19/26.
//

#ifndef CROSSOVER_ORDERCROSSOVER_H
#define CROSSOVER_ORDERCROSSOVER_H
#include "../CrossoverStrategy.h"

template <typename T>
class OrderCrossover : public CrossoverStrategy<T> {
    std::pair<int, int> generatePosition(int l);

public:
    std::vector<Chromosome<T>> makeCrossover(const Chromosome<T>& p1,const Chromosome<T>& p2) override;
};

#endif // CROSSOVER_ORDERCROSSOVER_H