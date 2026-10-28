#include "binary_mutation_method.h"
#include <random>

static random_device random_device_generator;
static mt19937 random_number_generator(random_device_generator());
uniform_real_distribution<double> random_probability(0.0, 1.0);

void binary_mutation_method::mutate(Chromosome<bool>& chromosome, double Pm)
{
    vector<bool>& genes = chromosome.get_genes();

    for (int i = 0; i < chromosome.size(); i++)
    {
        double ri = random_probability(random_number_generator);

        if (ri <= Pm)
        {
            genes[i] = !genes[i];
        }
    }
}
