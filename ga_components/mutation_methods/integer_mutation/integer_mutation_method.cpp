#include "integer_mutation_method.h"
#include <random>

static std::random_device random_device_generator;
static std::mt19937 random_generator(random_device_generator());

//swap mutation permutation
void integer_mutation_method::mutate(Chromosome<int>& chromosome , double Pm)
{
    vector<int>& genes = chromosome.get_genes();

    if (genes.size() < 2)
        return;

    static std::uniform_real_distribution<double> probability_distribution(0.0, 1.0);

    if (probability_distribution(random_generator) <= Pm)
    {
        std::uniform_int_distribution<int> position_distribution(0, static_cast<int>(genes.size()) - 1);

        int first_position = position_distribution(random_generator);
        int second_position = position_distribution(random_generator);

        while (first_position == second_position)
        {
            second_position = position_distribution(random_generator);
        }

        const int temp = genes[first_position];
        genes[first_position] = genes[second_position];
        genes[second_position] = temp;
    }
}
