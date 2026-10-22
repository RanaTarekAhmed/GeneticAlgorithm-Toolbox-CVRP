//
// Created by youse on 10/19/2026.
//

#ifndef GENETICALGORITHM_TOOLBOX_STEADY_STATE_REPLACEMENT_METHOD_H
#define GENETICALGORITHM_TOOLBOX_STEADY_STATE_REPLACEMENT_METHOD_H

// #include "..\replacement_method.h"
#include <stdexcept>

#include "../replacement_method.h"

template <typename T>
class steady_state_replacement_method : public replacement_method<T>
{
    int offspring_count;
public:
    steady_state_replacement_method(int offspringCount = 2)
        : offspring_count(offspringCount)
    {
        if (offspring_count <= 0)
            throw invalid_argument("Offspring count must be positive.");
    }

    int getRequiredNumOffspring(int populationSize) const override;

    vector<Chromosome<T>> replace(const vector<Chromosome<T>>& offsprings,const vector<Chromosome<T>>& population,
        const vector<Chromosome<T>>& parents) const override;
};


#endif //GENETICALGORITHM_TOOLBOX_STEADY_STATE_REPLACEMENT_METHOD_H
