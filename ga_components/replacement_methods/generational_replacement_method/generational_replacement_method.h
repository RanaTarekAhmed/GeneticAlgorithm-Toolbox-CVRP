//
// Created by youse on 10/19/2026.
//

#ifndef GENETICALGORITHM_TOOLBOX_GENERATIONAL_REPLACEMENT_METHOD_H
#define GENETICALGORITHM_TOOLBOX_GENERATIONAL_REPLACEMENT_METHOD_H
// #include "..\replacement_method.h"
#include <functional>

#include "../replacement_method.h"

template <typename T>
class generational_replacement_method : public replacement_method<T>
{
public:
    int getRequiredNumOffspring(int populationSize) const override;

    vector<Chromosome<T>> replace(const vector<Chromosome<T>>& offsprings,const vector<Chromosome<T>>& population,
        const vector<Chromosome<T>>& parents) const override;
};

#endif //GENETICALGORITHM_TOOLBOX_GENERATIONAL_REPLACEMENT_METHOD_H
