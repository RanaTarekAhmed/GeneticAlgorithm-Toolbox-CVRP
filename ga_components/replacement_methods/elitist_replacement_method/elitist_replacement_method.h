//
// Created by m.matar on 10/21/2026.
//

#ifndef GENETICALGORITHM_TOOLBOX_ELITIST_REPLACEMENT_METHOD_H
#define GENETICALGORITHM_TOOLBOX_ELITIST_REPLACEMENT_METHOD_H
//
// #include "..\replacement_method.h"
#include "../replacement_method.h"
#include <functional>
template <typename T>
class elitist_replacement_method : public replacement_method<T>
{
public:
    virtual vector<Chromosome<T>> replace(vector<Chromosome<T>>& offsprings,vector<Chromosome<T>>& population,const function<double(const Chromosome<T>&)>& fitness,int mx,int k=3) = 0;
};

#endif //GENETICALGORITHM_TOOLBOX_ELITIST_REPLACEMENT_METHOD_H