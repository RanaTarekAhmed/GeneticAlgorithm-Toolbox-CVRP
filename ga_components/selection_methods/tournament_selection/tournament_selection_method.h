//
// Created by youse on 10/19/2026.
//

#ifndef PROJECT_TOURNAMENT_SELECTION_METHOD_H
#define PROJECT_TOURNAMENT_SELECTION_METHOD_H

// #include "..\selection_method.h"
#include "../selection_method.h"

template <typename T>
class tournament_selection_method:public selection_method<T>
{
public:
    Chromosome<T> select(vector<Chromosome<T>>& population,const function<double(const Chromosome<T>&)>& fitness,bool mx)override;
};

#endif //PROJECT_TOURNAMENT_SELECTION_METHOD_H
