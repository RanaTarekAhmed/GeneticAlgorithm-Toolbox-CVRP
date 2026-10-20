//
// Created by youse on 10/18/2026.
//

#ifndef PROJECT_CHROMOSOME_REPRESENTATION_H
#define PROJECT_CHROMOSOME_REPRESENTATION_H
#include <random>

class chromosome_representation
{
protected:
    std::random_device rd;

public:
    virtual ~chromosome_representation() = default;
};

#endif //PROJECT_CHROMOSOME_REPRESENTATION_H
