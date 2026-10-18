//
// Created by ahmed on 10/18/26.
//

#ifndef CROSSOVER_MULTIPOINTCROSSOVER_H
#define CROSSOVER_MULTIPOINTCROSSOVER_H
#include <set>


class MultiPointCrossover {
};
std::vector<std::vector<int>>  multiPointCrossover(std::vector<std::vector<int> > representaion , double pc , int r1);

std::set< int> generatePosition(int l, int r1);
std::vector<int> makeCrossover(std::vector<int> p1, std::vector<int> p2 , std::set<int> positions);

#endif //CROSSOVER_MULTIPOINTCROSSOVER_H
