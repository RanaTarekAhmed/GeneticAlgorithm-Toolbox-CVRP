//
// Created by youse on 10/19/2026.
//

#include "generational_replacement_method.h"

#include <stdexcept>

template <typename T>
int generational_replacement_method<T>::getRequiredNumOffspring(int populationSize) const
{
    if (populationSize < 0)
    {
        throw invalid_argument("Population size cannot be negative.");
    }

    return populationSize;
}

template <typename T>
vector<Chromosome<T>>
generational_replacement_method<T>::replace(const vector<Chromosome<T>>& offsprings,const vector<Chromosome<T>>& population,
    const vector<Chromosome<T>>& parents) const
{
    if (offsprings.size() != population.size())
    {
        throw invalid_argument(
            "Generational replacement requires offspring count "
            "to equal population size."
        );
    }
    return offsprings;
}

template class generational_replacement_method<int>;
template class generational_replacement_method<bool>;
template class generational_replacement_method<double>;