//
// Created by youse on 10/19/2026.
//

#ifndef PROJECT_TOURNAMENT_SELECTION_METHOD_H
#define PROJECT_TOURNAMENT_SELECTION_METHOD_H

#include "..\selection_method.h"

template <typename T>
class tournament_selection_method:public selection_method<T>
{
public:
    vector<Chromosome<T>> select() override;
};

#endif //PROJECT_TOURNAMENT_SELECTION_METHOD_H
