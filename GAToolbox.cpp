#include "GAToolbox.h"

#include <algorithm>
#include <functional>
#include <stdexcept>

ga_toolbox::ga_toolbox(const std::vector<int>& search_space, const int n_generations, const float Pc,
                       const float Pm) :
    Pc(Pc),
    Pm(Pm),
    number_of_generations(n_generations)
{
    this->population = search_space;
    population_size = population.size();
}

double ga_toolbox::measure_fitness(const int& sol) const
{
    if (fitness_function == nullptr)
    {
        throw std::runtime_error("Fitness Function is not defined yet.");
    }
    return this->fitness_function(sol);
}

bool ga_toolbox::is_feasible(const int& sol)
{
    return std::find(population.begin(), population.end(), sol) != population.end();
}

void ga_toolbox::init_fitness_function(const std::function<double(const int&)>& fitness)
{
    this->fitness_function = fitness;
}

void ga_toolbox::set_chromosome_representation(chromosome_representation* c)
{
    if (c == nullptr)
    {
        throw std::invalid_argument("Chromosome representation cannot be null.");
    }
    delete this->chromo;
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

void ga_toolbox::set_crossover_method(crossover_method* x)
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
