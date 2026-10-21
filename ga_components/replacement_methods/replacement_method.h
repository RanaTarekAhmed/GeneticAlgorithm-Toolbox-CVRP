//
// Created by youse on 10/18/2026.
//

#ifndef PROJECT_REPLACEMENT_METHOD_H
#define PROJECT_REPLACEMENT_METHOD_H

#include "../chromosome_representation_methods/Chromosome.h"
#include <vector>

template <typename T>
class replacement_method
{
public:
    virtual vector<Chromosome<T>> replace(vector<Chromosome<T>>& offsprings) = 0;
    virtual ~replacement_method() = default;
};

#endif // PROJECT_REPLACEMENT_METHOD_H