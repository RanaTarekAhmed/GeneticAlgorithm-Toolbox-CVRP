//
// Created by youse on 10/19/2026.
//

#include "steady_state_replacement_method.h"
#include <algorithm>

template <typename T>
vector<Chromosome<T>> steady_state_replacement_method<T>::replace(vector<Chromosome<T>>& offsprings,vector<Chromosome<T>>& parents,vector<Chromosome<T>>& population)
{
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