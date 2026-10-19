//
// Created by ahmed on 10/19/26.
//

#ifndef CROSSOVER_ORDERCROSSOVER_H
#define CROSSOVER_ORDERCROSSOVER_H
#include "CrossoverStrategy.h"


class OrderCrossover: public CrossoverStrategy {
    private:
    std::pair<int,int> generatePosition(int l);

    public:
    std::vector<std::vector<int> > makeCrossover(std::vector<int> p1,
                                                 std::vector<int> p2) override;
};


#endif //CROSSOVER_ORDERCROSSOVER_H
