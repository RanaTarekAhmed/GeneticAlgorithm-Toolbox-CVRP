
#include "elitist_replacement_method.h"

#include <stdexcept>

template <typename T>
int elitist_replacement_method<T>::getRequiredNumOffspring(int populationSize) const
{
    if (populationSize < 0 || k < 0 || k > populationSize)
        throw invalid_argument("Invalid population size or elite count.");
    return populationSize - k;
}

template <typename T>
vector<Chromosome<T>> elitist_replacement_method<T>::replace(const vector<Chromosome<T>>& offsprings,const vector<Chromosome<T>>& population,
    const vector<Chromosome<T>>& parents) const
{

    if (k < 0 || k > population.size())
        throw invalid_argument("Invalid elite count.");

    if (offsprings.size() != population.size() - k)
        throw invalid_argument("Incorrect offspring count.");

    vector<Chromosome<T>> result;
    for (int i = 0; i < offsprings.size(); i++)
    {
        result.push_back(offsprings[i]);
    }
    vector<pair<Chromosome<T>,double>> fitnessChromo;
    for (int i = 0; i < population.size(); i++)
    {
        fitnessChromo.push_back({population[i],population[i].get_fitness()});
    }
    if(mx) sort(fitnessChromo.begin(),fitnessChromo.end(),[](auto& a,auto& b){return a.second>b.second;});
    else sort(fitnessChromo.begin(),fitnessChromo.end(),[](auto& a,auto& b){return a.second<b.second;});
    for (int i = 0; i < k; i++)
    {
        result.push_back(fitnessChromo[i].first);
    }
    return result;
}

template class elitist_replacement_method<int>;
template class elitist_replacement_method<bool>;
template class elitist_replacement_method<double>;