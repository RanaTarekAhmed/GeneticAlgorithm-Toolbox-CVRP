//
// Created by youse on 10/19/2026.
//

#include "steady_state_replacement_method.h"
#include <algorithm>

template <typename T>
vector<Chromosome<T>> steady_state_replacement_method<T>::replace(vector<Chromosome<T>>& offsprings,vector<Chromosome<T>>& parents,vector<Chromosome<T>>& population)
{
    vector<Chromosome<T>> result;
    vector<int> deleted;
    for (int i = 0; i < population.size(); i++)
    {
        bool flag = true;
        for (int j = 0; j < parents.size(); j++)
        {
            if (find(deleted.begin(), deleted.end(), j) != deleted.end()) continue;
            if (parents[j] == population[i])
            {
                deleted.push_back(j);
                flag = false;
                break;
            }
        }
        if (flag) result.push_back(population[i]);
    }
    for (int i = 0; i < offsprings.size(); i++)
    {
        result.push_back(offsprings[i]);
    }
    return result;
}