//
// Created by youse on 10/19/2026.
//

#ifndef PROJECT_ROULETTE_WHEEL_SELECTION_METHOD_H
#define PROJECT_ROULETTE_WHEEL_SELECTION_METHOD_H
#include "ga_components\selection_methods\selection_method.h"

class roulette_wheel_selection_method:public selection_method
{
public:
    void select() override;
};

#endif //PROJECT_ROULETTE_WHEEL_SELECTION_METHOD_H
