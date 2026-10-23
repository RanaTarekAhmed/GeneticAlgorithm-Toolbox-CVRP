//
// Created by youse on 10/19/2026.
//

#include <map>
#include <random>
#include <tuple>
#include "rank_selection_method.h"

template <typename T>
Chromosome<T> rank_selection_method<T> :: select(vector<Chromosome<T>>& population,bool mx)
{
    vector<pair<Chromosome<T>,double>> ChromoFitness;
    for (Chromosome<T> chromosome : population)
    {
        ChromoFitness.push_back({chromosome,chromosome.get_fitness()});
    }
    if (mx)sort(ChromoFitness.begin(),ChromoFitness.end(),[](auto& a,auto& b){return a.second > b.second;});
    else sort(ChromoFitness.begin(),ChromoFitness.end(),[](auto& a,auto& b){return a.second < b.second;});
    vector<tuple<Chromosome<T>,double,long double>> wheel;
    long double n=population.size()*(population.size()+1)/2.0L;
    wheel.push_back({ChromoFitness[0].first,0,population.size()/n});
    for (int i=1;i<ChromoFitness.size();i++)
    {
        wheel.push_back({ChromoFitness[i].first,get<2>(wheel[i - 1]),get<2>(wheel[i - 1])+(population.size()-i)/n});
    }
    double r = (double)rand() / RAND_MAX;
    for (int i=0;i<wheel.size();i++)
    {
        if (r<get<2>(wheel[i]) && r>=get<1>(wheel[i])) return get<0>(wheel[i]);
    }
    return get<0>(wheel.back());
}

template class rank_selection_method<int>;
template class rank_selection_method<bool>;
template class rank_selection_method<double>;