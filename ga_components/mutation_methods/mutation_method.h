//
// Created by youse on 10/18/2026.
//

#ifndef PROJECT_MUTATION_METHOD_H
#define PROJECT_MUTATION_METHOD_H
#include "../chromosome_representation_methods/Chromosome.h"
template <typename T>
class mutation_method
{
public:
    virtual void mutate(Chromosome<T>& chromosome, double Pm) = 0;
    virtual ~mutation_method() = default;
};
#endif //PROJECT_MUTATION_METHOD_H
