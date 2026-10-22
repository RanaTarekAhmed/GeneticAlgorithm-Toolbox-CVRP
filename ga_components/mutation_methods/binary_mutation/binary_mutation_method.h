#ifndef PROJECT_BINARY_MUTATION_METHOD_H
#define PROJECT_BINARY_MUTATION_METHOD_H

#include "../mutation_method.h"
#include "../../chromosome_representation_methods/Chromosome.h"

class binary_mutation_method : public mutation_method<bool>
{
    double Pm;

public:
    explicit binary_mutation_method(const double pm = 0.1)
        : Pm(pm)
    {
    }

    void mutate(Chromosome<bool>& chromosome) override;
};

#endif // PROJECT_BINARY_MUTATION_METHOD_H
