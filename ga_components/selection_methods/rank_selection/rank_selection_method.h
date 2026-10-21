//
// Created by youse on 10/19/2026.
//

#ifndef PROJECT_RANK_SELECTION_METHOD_H
#define PROJECT_RANK_SELECTION_METHOD_H
#include "../selection_method.h"

template <typename T>
class rank_selection_method : public selection_method<T>
{
public:
    Chromosome<T> select(vector<Chromosome<T>>& population,const function<double(const Chromosome<T>&)>& fitness,bool mx) override;
};

#endif //PROJECT_RANK_SELECTION_METHOD_H
