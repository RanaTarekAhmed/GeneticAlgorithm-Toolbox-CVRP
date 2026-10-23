//
// Created by youse on 10/19/2026.
//

#include "roulette_wheel_selection_method.h"

template <typename T>
Chromosome<T> roulette_wheel_selection_method<T> :: select (vector<Chromosome<T>>& population,bool mx)
{
    long double sumfitness=0;
    vector<pair<Chromosome<T>,double>> ChromoFitness;
    for (Chromosome<T> chromosome : population)
    {
        ChromoFitness.push_back({chromosome,chromosome.get_fitness()});
        if (mx)sumfitness+=chromosome.get_fitness();
        else sumfitness+=1/(chromosome.get_fitness()+1);
    }
    vector<tuple<Chromosome<T>,long double,long double>> wheel;
    wheel.push_back({ChromoFitness[0].first,0,(mx?ChromoFitness[0].second:1/(ChromoFitness[0].second+1))/sumfitness});
    for (int i=1;i<ChromoFitness.size();i++)
    {
        double f=(mx?ChromoFitness[i].second:1/(ChromoFitness[i].second+1));
        wheel.push_back({ChromoFitness[i].first,get<2>(wheel[i - 1]),get<2>(wheel[i - 1])+f/sumfitness});
    }
    double r = (double)rand() / ((double)RAND_MAX+1);
    for (int i=0;i<wheel.size();i++)
    {
        if (r<get<2>(wheel[i]) && r>=get<1>(wheel[i])) return get<0>(wheel[i]);
    }
    return get<0>(wheel.back());
}

template class roulette_wheel_selection_method<int>;
template class roulette_wheel_selection_method<bool>;
template class roulette_wheel_selection_method<double>;
