//
// Created by youse on 10/18/2026.
//

#include "binary_representation.h"

#include <random>

#include "GAToolbox.h"

void binary_representation::initialize_chromosome(const int& population_size)
{
    std::mt19937 gen(rd());

    std::uniform_int_distribution dis(0, 1);
    for (int i = 0; i < population_size; ++i)
    {
        this->chromosome.push_back(dis(gen));
    }
}
