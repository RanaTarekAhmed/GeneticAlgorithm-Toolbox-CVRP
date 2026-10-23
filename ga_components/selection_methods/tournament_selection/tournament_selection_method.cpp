//
// Created by youse on 10/19/2026.
//

#include "tournament_selection_method.h"
#include <vector>
#include <random>
using namespace std;

template <typename T>
Chromosome<T> tournament_selection_method<T>::select(vector<Chromosome<T>>& population,bool mx)
{
    int x=rand()%population.size(),y=rand()%population.size();
    Chromosome<T>& p1=population[x],&p2=population[y];
    if (mx) {return (p1.get_fitness()>p2.get_fitness()?p1:p2);}
    else {return (p2.get_fitness()>p1.get_fitness()?p1:p2);}
}

template class tournament_selection_method<int>;
template class tournament_selection_method<bool>;
template class tournament_selection_method<double>;