//
// Created by youse on 10/19/2026.
//

#ifndef PROJECT_INTEGER_MUTATION_METHOD_H
#define PROJECT_INTEGER_MUTATION_METHOD_H
#include "../mutation_method.h"
#include "../../chromosome_representation_methods/Chromosome.h"

class integer_mutation_method : public mutation_method<int> {
public:
    void mutate(Chromosome<int>& chromosome , double Pm) override;
};

#endif //PROJECT_INTEGER_MUTATION_METHOD_H
