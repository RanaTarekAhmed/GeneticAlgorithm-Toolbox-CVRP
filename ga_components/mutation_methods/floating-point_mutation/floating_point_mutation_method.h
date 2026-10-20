//
// Created by youse on 10/19/2026.
//

#ifndef PROJECT_FLOATING_POINT_MUTATION_METHOD_H
#define PROJECT_FLOATING_POINT_MUTATION_METHOD_H
#include "../mutation_method.h"
#include "../../chromosome_representation_methods/Chromosome.h"

class floating_point_mutation_method : public mutation_method<double>
{
public:
    void mutate(Chromosome<double> &chromosome) override;
};

#endif //PROJECT_FLOATING_POINT_MUTATION_METHOD_H
