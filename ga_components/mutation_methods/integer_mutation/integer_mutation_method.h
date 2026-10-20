//
// Created by youse on 10/19/2026.
//

#ifndef PROJECT_INTEGER_MUTATION_METHOD_H
#define PROJECT_INTEGER_MUTATION_METHOD_H
#include "ga_components\mutation_methods\mutation_method.h"

class integer_mutation_method : public mutation_method
{
public:
    void mutate() override;
};

#endif //PROJECT_INTEGER_MUTATION_METHOD_H
