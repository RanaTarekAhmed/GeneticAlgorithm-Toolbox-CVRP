//
// Created by youse on 10/19/2026.
//

#ifndef PROJECT_INTEGER_REPRESENTATION_H
#define PROJECT_INTEGER_REPRESENTATION_H
#include <vector>

#include "..\chromosome_representation.h"

class integer_representation : public chromosome_representation
{
public:
    std::vector<int> chromosome;
    void initialize_chromosome(const int& population_size) override;
};

#endif //PROJECT_INTEGER_REPRESENTATION_H
