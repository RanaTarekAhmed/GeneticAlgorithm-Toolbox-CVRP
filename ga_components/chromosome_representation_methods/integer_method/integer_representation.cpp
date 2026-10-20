//
// Created by youse on 10/19/2026.
//

#include "integer_representation.h"

void integer_representation::initialize_chromosome(const int& population_size)
{
    for (int i = 0; i < population_size; ++i)
    {
        this->chromosome.push_back(i + 1);
    }
}
