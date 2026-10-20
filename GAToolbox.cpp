#include "GAToolbox.h"

#include <functional>
#include <stdexcept>

ga_toolbox::ga_toolbox(const chromosome_representation_enum c, std::vector<chromosome_representation>* population,
                       const ga_config& config) : chromo(c), config(config)
{
    this->population = population;
}

double ga_toolbox::measure_fitness(const int& sol) const
{
    if (fitness_function == nullptr)
    {
        throw std::runtime_error("Fitness Function is not defined yet.");
    }
    return this->fitness_function(sol);
}

bool ga_toolbox::is_feasible(const std::function<bool(const chromosome_representation&)>& feasibility)
{
    // TODO: Implement feasibility checking algorithm
}

void ga_toolbox::init_fitness_function(const std::function<double(const chromosome_representation&)>& fitness)
{
    // TODO: define fitness function
}

void ga_toolbox::set_chromosome_representation(const chromosome_representation_enum c)
{
    this->chromo = c;
}

void ga_toolbox::set_selection_method(selection_method* s)
{
    if (s == nullptr)
    {
        throw std::invalid_argument("Selection method cannot be null.");
    }
    delete this->selection;
    this->selection = s;
}

void ga_toolbox::set_crossover_method(CrossoverStrategy* x)
{
    if (x == nullptr)
    {
        throw std::invalid_argument("Crossover method cannot be null.");
    }
    delete this->crossover;
    this->crossover = x;
}

void ga_toolbox::set_mutation_method(mutation_method* m)
{
    if (m == nullptr)
    {
        throw std::invalid_argument("Mutation method cannot be null.");
    }
    delete this->mutation;
    this->mutation = m;
}

void ga_toolbox::set_replacement_method(replacement_method* r)
{
    if (r == nullptr)
    {
        throw std::invalid_argument("Replacement method cannot be null.");
    }
    delete this->replacement;
    this->replacement = r;
}
