//
// Created by youse on 10/19/2026.
//

#ifndef PROJECT_ROULETTE_WHEEL_SELECTION_METHOD_H
#define PROJECT_ROULETTE_WHEEL_SELECTION_METHOD_H
#include "../selection_method.h"

template <typename T>
class roulette_wheel_selection_method : public selection_method<T>
{
public:
    Chromosome<T> select(vector<Chromosome<T>>& population,const function<double(const Chromosome<T>&)>& fitness,bool mx) override;
};

#endif //PROJECT_ROULETTE_WHEEL_SELECTION_METHOD_H
