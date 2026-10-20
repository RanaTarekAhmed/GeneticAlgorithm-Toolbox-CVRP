//
// Created by youse on 10/18/2026.
//

#ifndef PROJECT_BINARY_REPRESENTATION_H
#define PROJECT_BINARY_REPRESENTATION_H
#include <vector>

#include "..\chromosome_representation.h"

class binary_representation : public chromosome_representation
{
public:
    std::vector<bool> chromosome;
    void initialize_chromosome(const int& population_size) override;
};

#endif //PROJECT_BINARY_REPRESENTATION_H
