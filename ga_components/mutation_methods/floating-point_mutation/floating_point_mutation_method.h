//
// Created by youse on 10/19/2026.
//

#ifndef PROJECT_FLOATING_POINT_MUTATION_METHOD_H
#define PROJECT_FLOATING_POINT_MUTATION_METHOD_H
#include "ga_components\mutation_methods\mutation_method.h"

class floating_point_mutation_method : public mutation_method
{
public:
    void mutate() override;
};

#endif //PROJECT_FLOATING_POINT_MUTATION_METHOD_H
