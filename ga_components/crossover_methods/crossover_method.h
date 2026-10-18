//
// Created by youse on 10/18/2026.
//

#ifndef PROJECT_CROSSOVER_METHOD_H
#define PROJECT_CROSSOVER_METHOD_H
#include <string>

class crossover_method
{
public:
    virtual std::pair<std::string, std::string> make_crossover(const std::string& parent1,
                                                               const std::string& parent2) = 0;
    virtual ~crossover_method() = default;
};
#endif //PROJECT_CROSSOVER_METHOD_H
