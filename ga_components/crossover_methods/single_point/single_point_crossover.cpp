//
// Created by youse on 10/18/2026.
//

#include "single_point_crossover.h"

std::pair<std::string, std::string> single_point_crossover::make_crossover(const std::string& parent1,
                                                                           const std::string& parent2)
{
    std::string offspring1 = parent1;
    std::string offspring2 = parent2;
    // TODO: implement single-point crossover

    return {offspring1, offspring2};
}
