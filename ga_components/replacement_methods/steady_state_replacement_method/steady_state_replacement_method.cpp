//
// Created by youse on 10/19/2026.
//

#include "steady_state_replacement_method.h"
#include <algorithm>
#include <stdexcept>

template <typename T>
int steady_state_replacement_method<T>::getRequiredNumOffspring(int populationSize) const
{
    if (populationSize < 0)
        throw invalid_argument("Invalid population or offspring count.");

    return min(populationSize, offspring_count);
}


template <typename T>
vector<Chromosome<T>> steady_state_replacement_method<T>::replace(const vector<Chromosome<T>>& offsprings,const vector<Chromosome<T>>& population,
    const vector<Chromosome<T>>& parents) const{
    if (offsprings.size() > population.size())
        throw invalid_argument("Too many offspring.");
    if (parents.size() < offsprings.size())
        throw invalid_argument("Not enough parents for replacement.");

    vector<Chromosome<T>> result,deleted;
    for (int i = 0; i < offsprings.size(); i++)
    {
        result.push_back(offsprings[i]);
    }

    for (int i = 0; i < population.size(); i++)
    {
        if (result.size() == population.size()) break;
        bool flag = true,flg=false;
        for (int j = 0; j < parents.size(); j++)
        {
            for (int k = 0; k < deleted.size(); k++)
            {
                if (parents[j] == deleted[k]){flg=true; break;}
            }
            if (flg) break;
            if (parents[j] == population[i])
            {
                deleted.push_back(parents[j]);
                flag = false;
                break;
            }
        }
        if (flag) result.push_back(population[i]);
    }
    return result;
}

template class steady_state_replacement_method<int>;
template class steady_state_replacement_method<bool>;
template class steady_state_replacement_method<double>;