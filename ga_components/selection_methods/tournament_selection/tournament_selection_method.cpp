//
// Created by youse on 10/19/2026.
//

#include "tournament_selection_method.h"
#include <vector>
#include <random>
using namespace std;

template <typename T>
Chromosome<T> tournament_selection_method<T>::select(vector<Chromosome<T>>& population,const function<double(const Chromosome<T>&)>& fitness,bool mx)
{
    int x=rand()%population.size(),y=rand()%population.size();
    Chromosome<T>& p1=population[x],&p2=population[y];
    if (mx) {return (fitness(p1)>fitness(p2)?p1:p2);}
    else {return (fitness(p2)>fitness(p1)?p1:p2);}
}