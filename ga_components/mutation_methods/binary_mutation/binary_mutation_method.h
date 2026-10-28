#ifndef PROJECT_BINARY_MUTATION_METHOD_H
#define PROJECT_BINARY_MUTATION_METHOD_H

#include "../mutation_method.h"
#include "../../chromosome_representation_methods/Chromosome.h"

class binary_mutation_method : public mutation_method<bool>
{
public:
    void mutate(Chromosome<bool>& chromosome, double Pm) override;
};

#endif // PROJECT_BINARY_MUTATION_METHOD_H
