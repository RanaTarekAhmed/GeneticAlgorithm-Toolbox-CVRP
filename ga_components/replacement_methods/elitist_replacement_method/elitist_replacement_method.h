//
// Created by m.matar on 10/21/2026.
//

#ifndef GENETICALGORITHM_TOOLBOX_ELITIST_REPLACEMENT_METHOD_H
#define GENETICALGORITHM_TOOLBOX_ELITIST_REPLACEMENT_METHOD_H
//
// #include "..\replacement_method.h"
#include "../replacement_method.h"
#include <functional>
#include <stdexcept>

template <typename T>
class elitist_replacement_method : public replacement_method<T>
{
    int k;
    const function<double(const Chromosome<T>&)>& fitness;
    bool mx;
public:
    elitist_replacement_method(const function<double(const Chromosome<T>&)>& fitness,bool mx = true,int eliteCount = 1)
        : k(eliteCount),fitness(fitness),mx(mx)
    {
        if (k <= 0)
            throw invalid_argument("Elite count must be positive.");
    }
    int getRequiredNumOffspring(int populationSize) const override;
    vector<Chromosome<T>> replace(const vector<Chromosome<T>>& offsprings,const vector<Chromosome<T>>& population,
        const vector<Chromosome<T>>& parents) const override;
};

#endif //GENETICALGORITHM_TOOLBOX_ELITIST_REPLACEMENT_METHOD_H