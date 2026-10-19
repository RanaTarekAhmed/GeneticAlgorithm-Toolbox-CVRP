//
// Created by ahmed on 10/19/26.
//

#ifndef CROSSOVER_CROSSOVERSTRATEGY_H
#define CROSSOVER_CROSSOVERSTRATEGY_H

#include <vector>

class CrossoverStrategy {
public:
    virtual std::vector<std::vector<int> > makeCrossover(std::vector<int> p1,
                                                         std::vector<int> p2) = 0;

    virtual ~CrossoverStrategy() = default;
};


#endif //CROSSOVER_CROSSOVERSTRATEGY_H
