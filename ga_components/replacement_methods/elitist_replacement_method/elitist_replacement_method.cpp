
#include "elitist_replacement_method.h"

template <typename T>
vector<Chromosome<T>> elitist_replacement_method<T>::replace(vector<Chromosome<T>>& offsprings,vector<Chromosome<T>>& parents,const function<double(const Chromosome<T>&)>& fitness,int mx,int k)
{
    vector<Chromosome<T>> result;
    for (int i = 0; i < offsprings.size(); i++)
    {
        result.push_back(offsprings[i]);
    }
    vector<pair<Chromosome<T>,double>> fitnessChromo;
    for (int i = 0; i < parents.size(); i++)
    {
        fitnessChromo.push_back({parents[i],fitness(parents[i])});
    }
    if(mx) sort(fitnessChromo.begin(),fitnessChromo.end(),[](auto& a,auto& b){return a.second>b.second;});
    else sort(fitnessChromo.begin(),fitnessChromo.end(),[](auto& a,auto& b){return a.second<b.second;});
    for (int i = 0; i < k; i++)
    {
        result.push_back(fitnessChromo[i].first);
    }
    return result;
}