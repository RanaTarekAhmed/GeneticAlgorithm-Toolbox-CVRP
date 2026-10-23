//
// Created by youse on 10/18/2026.
//

#ifndef PROJECT_SELECTION_METHOD_H
#define PROJECT_SELECTION_METHOD_H

#include "../chromosome_representation_methods/Chromosome.h"
#include <vector>
#include <functional>

template <typename T>
class selection_method
{
public:
    virtual Chromosome<T> select(vector<Chromosome<T>>& population,bool mx) = 0;
    virtual ~selection_method() = default;
};

#endif // PROJECT_SELECTION_METHOD_H