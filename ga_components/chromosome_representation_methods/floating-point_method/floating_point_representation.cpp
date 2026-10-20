//
// Created by youse on 10/19/2026.
//

#include "floating_point_representation.h"

void floating_point_representation::initialize_chromosome(const int& population_size)
{
    std::mt19937 gen(rd());

    std::uniform_real_distribution dis(0.0, 1.0);
    for (int i = 0; i < population_size; ++i)
    {
        this->chromosome.push_back(dis(gen));
    }
}
