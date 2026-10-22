#ifndef PROJECT_FLOATING_POINT_MUTATION_METHOD_H
#define PROJECT_FLOATING_POINT_MUTATION_METHOD_H

#include "../mutation_method.h"
#include "../../chromosome_representation_methods/Chromosome.h"
#include <stdexcept>

class floating_mutation_method : public mutation_method<double>
{
    double Pm;
    std::vector<double> lower_bounds;
    std::vector<double> upper_bounds;

public:
    floating_mutation_method(
        const std::vector<double>& lb,
        const std::vector<double>& ub,
        const double pm = 0.1
    )
        : Pm(pm), lower_bounds(lb), upper_bounds(ub)
    {
        if (lower_bounds.size() != upper_bounds.size())
        {
            throw std::invalid_argument(
                "Lower and upper bounds must have the same size."
            );
        }

        for (int i = 0; i < lower_bounds.size(); i++)
        {
            if (lower_bounds[i] > upper_bounds[i])
            {
                throw std::invalid_argument(
                    "A lower bound cannot exceed its upper bound."
                );
            }
        }
    }

    void mutate(Chromosome<double>& chromosome) override;
};

#endif
