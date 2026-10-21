//
// Created by youse on 10/19/2026.
//

#ifndef GENETICALGORITHM_TOOLBOX_GENERATIONAL_REPLACEMENT_METHOD_H
#define GENETICALGORITHM_TOOLBOX_GENERATIONAL_REPLACEMENT_METHOD_H
// #include "..\replacement_method.h"
#include "../replacement_method.h"

template <typename T>
class generational_replacement_method : public replacement_method<T>
{
public:
    virtual vector<Chromosome<T>> replace(vector<Chromosome<T>>& offsprings) = 0;
};

#endif //GENETICALGORITHM_TOOLBOX_GENERATIONAL_REPLACEMENT_METHOD_H
