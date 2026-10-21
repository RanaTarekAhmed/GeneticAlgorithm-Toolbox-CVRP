#include "GAToolbox.h"

#include <functional>
#include <stdexcept>

template <typename T>
ga_toolbox<T>::ga_toolbox(std::vector<Chromosome<T>>* population,
                          const ga_config& config) : config(config), population(population),
                                                     selection(nullptr), crossover(nullptr), mutation(nullptr),
                                                     replacement(nullptr)
{
}

template <typename T>
double ga_toolbox<T>::measure_fitness(const Chromosome<T>& chromosome) const
{
    if (fitness_function == nullptr)
    {
        throw std::runtime_error("Fitness Function is not defined yet.");
    }
    return this->fitness_function(chromosome);
}

template <typename T>
void ga_toolbox<T>::init_feasibility_function(const function<bool(const Chromosome<T>&)>& feasibility_fn)
{
    this->feasibility = feasibility_fn;
}

template <typename T>
void ga_toolbox<T>::init_fitness_function(const std::function<double(const Chromosome<T>&)>& fitness)
{
    fitness_function = fitness;
}

template <typename T>
void ga_toolbox<T>::set_selection_method(selection_method<T>* s)
{
    if (s == nullptr)
    {
        throw std::invalid_argument("Selection method cannot be null.");
    }
    delete this->selection;
    this->selection = s;
}

template <typename T>
void ga_toolbox<T>::set_crossover_method(CrossoverStrategy<T>* x)
{
    if (x == nullptr)
    {
        throw std::invalid_argument("Crossover method cannot be null.");
    }
    delete this->crossover;
    this->crossover = x;
}

template <typename T>
void ga_toolbox<T>::set_mutation_method(mutation_method<T>* m)
{
    if (m == nullptr)
    {
        throw std::invalid_argument("Mutation method cannot be null.");
    }
    delete this->mutation;
    this->mutation = m;
}

template <typename T>
void ga_toolbox<T>::set_replacement_method(replacement_method<T>* r)
{
    if (r == nullptr)
    {
        throw std::invalid_argument("Replacement method cannot be null.");
    }
    delete this->replacement;
    this->replacement = r;
}

template <typename T>
void ga_toolbox<T>::run() const
{
    while (config.number_of_generations)
    {
        // TODO: Write the algo of the GA
    }
}
