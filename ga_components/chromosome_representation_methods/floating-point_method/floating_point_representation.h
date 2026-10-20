//
// Created by youse on 10/19/2026.
//

#ifndef PROJECT_FLOATING_POINT_REPRESENTATION_H
#define PROJECT_FLOATING_POINT_REPRESENTATION_H
#include <vector>

#include "ga_components\chromosome_representation_methods\chromosome_representation.h"

class floating_point_representation : public chromosome_representation
{
public:
    std::vector<float> chromosome;
    void initialize_chromosome(const int& population_size) override;
};

#endif //PROJECT_FLOATING_POINT_REPRESENTATION_H
