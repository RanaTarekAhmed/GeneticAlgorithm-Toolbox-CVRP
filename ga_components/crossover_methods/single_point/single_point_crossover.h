//
// Created by youse on 10/18/2026.
//

#ifndef PROJECT_SINGLE_POINT_CROSSOVER_H
#define PROJECT_SINGLE_POINT_CROSSOVER_H
#include "..\crossover_method.h"

class single_point_crossover : public crossover_method
{
public:
    std::pair<std::string, std::string> make_crossover(const std::string& parent1,
                                                       const std::string& parent2) override;
};

#endif //PROJECT_SINGLE_POINT_CROSSOVER_H
