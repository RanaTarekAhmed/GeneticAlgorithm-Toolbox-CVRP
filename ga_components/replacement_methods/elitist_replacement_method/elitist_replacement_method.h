//
// Created by m.matar on 10/21/2026.
//

#ifndef GENETICALGORITHM_TOOLBOX_ELITIST_REPLACEMENT_METHOD_H
#define GENETICALGORITHM_TOOLBOX_ELITIST_REPLACEMENT_METHOD_H

#include "..\replacement_method.h"
template <typename T>
class elitist_replacement_method : public replacement_method<T>
{
public:
    virtual vector<Chromosome<T>> replace() = 0;
};

#endif //GENETICALGORITHM_TOOLBOX_ELITIST_REPLACEMENT_METHOD_H