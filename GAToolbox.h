#ifndef PROJECT_GAToolbox_H
#define PROJECT_GAToolbox_H

#include <functional>
#include <vector>
#include <random>
#include <stdexcept>
#include "ga_components/chromosome_representation_methods/Chromosome.h"
#include "ga_components/crossover_methods/CrossoverStrategy.h"
#include "ga_components/mutation_methods/mutation_method.h"
#include "ga_components/replacement_methods/replacement_method.h"
#include "ga_components/selection_methods/selection_method.h"

struct ga_config
{
    std::random_device rd;
    float Pc; // probability of the crossover
    float Pm; // probability of the mutation
    int number_of_generations; // take it from user or init
    int population_size;
    int r1; // number of the crossover points
    bool is_max;

    ga_config(const float pc, const float pm, const int number_of_generations, const int population_size, const int r1,
              const bool& is_max)
        :
        Pc(pc),
        Pm(pm),
        number_of_generations(number_of_generations),
        population_size(population_size),
        r1(r1),
        is_max(is_max)
    {
        if (Pm < 0.001f || Pm > 0.1f)
        {
            throw std::invalid_argument(
                "Pm must be between 0.001 and 0.1."
            );
        }
    }

    ga_config(const ga_config& other)
        :
        Pc(other.Pc),
        Pm(other.Pm),
        number_of_generations(other.number_of_generations),
        population_size(other.population_size),
        r1(other.r1),
        is_max(other.is_max)
    {
    }

    ga_config& operator=(const ga_config& other)
    {
        if (this == &other)
            return *this;
        Pc = other.Pc;
        Pm = other.Pm;
        number_of_generations = other.number_of_generations;
        population_size = other.population_size;
        r1 = other.r1;
        is_max = other.is_max;
        return *this;
    }
};

template <typename T>
class ga_toolbox
{
    selection_method<T>* selection;
    CrossoverStrategy<T>* crossover;
    mutation_method<T>* mutation;
    replacement_method<T>* replacement;

    std::function<double(const Chromosome<T>&)> fitness_function = nullptr;
    std::function<bool(const Chromosome<T>&)> feasibility = nullptr;

    ga_config config;

    std::vector<Chromosome<T>>* population;

    void init_feasibility_function(const std::function<bool(const Chromosome<T>&)>& feasibility_fn);
    double measure_fitness(const Chromosome<T>& chromosome) const;

public:
    ga_toolbox(std::vector<Chromosome<T>>* population,
               const ga_config& config);

    void init_fitness_function(const std::function<double(const Chromosome<T>&)>& fitness);
    void set_selection_method(selection_method<T>* s);
    void set_crossover_method(CrossoverStrategy<T>* x);
    void set_mutation_method(mutation_method<T>* m);
    void set_replacement_method(replacement_method<T>* r);
    void run() const;

    ~ga_toolbox()
    {
        delete selection;
        delete mutation;
        delete crossover;
        delete replacement;
    }
};

#endif
