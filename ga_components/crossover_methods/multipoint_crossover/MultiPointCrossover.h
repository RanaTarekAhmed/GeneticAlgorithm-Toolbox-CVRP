//
// Created by ahmed on 10/18/26.
//

#ifndef CROSSOVER_MULTIPOINTCROSSOVER_H
#define CROSSOVER_MULTIPOINTCROSSOVER_H
#include <set>

#include "../CrossoverStrategy.h"


class MultiPointCrossover : public CrossoverStrategy {
private:
    int r;
    std::set<int> generatePosition(int l, int r1);

public :
    explicit MultiPointCrossover(int r);

    std::vector<std::vector<int> > makeCrossover(std::vector<int> p1,
                                                 std::vector<int> p2) override;
};

#endif //CROSSOVER_MULTIPOINTCROSSOVER_H
