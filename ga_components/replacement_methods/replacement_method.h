//
// Created by youse on 10/18/2026.
//

#ifndef PROJECT_REPLACEMENT_METHOD_H
#define PROJECT_REPLACEMENT_METHOD_H

#include "../chromosome_representation_methods/Chromosome.h"
#include <vector>
using namespace std;

template <typename T>
class replacement_method
{
public:
    virtual int getRequiredNumOffspring(int populationSize) const = 0;

    virtual vector<Chromosome<T>> replace(const vector<Chromosome<T>>& offsprings,const vector<Chromosome<T>>& population,
        const vector<Chromosome<T>>& parents) const = 0;

    virtual ~replacement_method() = default;
};

#endif // PROJECT_REPLACEMENT_METHOD_H