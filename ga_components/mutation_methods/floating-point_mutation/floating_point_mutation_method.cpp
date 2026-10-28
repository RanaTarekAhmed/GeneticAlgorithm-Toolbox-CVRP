#include "floating_point_mutation_method.h"
#include <random>
#include <stdexcept>

static std::random_device random_device_generator;
static std::mt19937 random_generator(random_device_generator());

void floating_mutation_method::mutate(Chromosome<double>& chromosome , double Pm)
{
    std::vector<double>& genes = chromosome.get_genes();

    for (int i = 0; i < chromosome.size(); i++)
    {
        if (genes[i] < lower_bounds[i] ||
            genes[i] > upper_bounds[i])
        {
            throw std::invalid_argument(
                "Gene value must be within its bounds."
            );
        }
    }

    std::uniform_real_distribution<double> probability_distribution(0.0, 1.0);

    for (int i = 0; i < chromosome.size(); i++)
    {
        double mutation_probability = probability_distribution(random_generator);
        if (mutation_probability <= Pm)
        {
            double delta_L = genes[i] - lower_bounds[i];
            double delta_U = upper_bounds[i] - genes[i];

            double r1 = probability_distribution(random_generator);
            double delta;

            if (r1 <= 0.5) delta = delta_L;
            else delta = delta_U;

            std::uniform_real_distribution<double> change_distribution(0.0, delta);
            double r2 = change_distribution(random_generator);

            if (r1 <= 0.5) genes[i] = genes[i] - r2;
            else genes[i] = genes[i] + r2;
        }
    }
}