#ifndef PROJECT_GAToolbox_H
#define PROJECT_GAToolbox_H

#include <functional>
#include <vector>

#include "ga_components\chromosome_representation_methods\chromosome_representation.h"
#include "ga_components\crossover_methods\CrossoverStrategy.h"
#include "ga_components\mutation_methods\mutation_method.h"
#include "ga_components\replacement_methods\replacement_method.h"
#include "ga_components\selection_methods\selection_method.h"

// // for ahmed linux :)
// #include "ga_components/chromosome_representation_methods/chromosome_representation.h"
// #include "ga_components/crossover_methods/CrossoverStrategy.h"
// #include "ga_components/mutation_methods/mutation_method.h"
// #include "ga_components/replacement_methods/replacement_method.h"
// #include "ga_components/selection_methods/selection_method.h"

enum chromosome_representation_enum
{
    binary,
    integer,
    floating_point
};

class ga_config
{
    std::random_device rd;
    float Pc; // probability of the crossover
    float Pm; // probability of the mutation
    int number_of_generations; // take it from user or init
    int population_size;
    int r1; // number of the crossover points

public:
    ga_config(const float pc, const float pm, const int number_of_generations, const int population_size, const int r1)
        :
        Pc(pc),
        Pm(pm),
        number_of_generations(number_of_generations),
        population_size(population_size),
        r1(r1)
    {
    }

    ga_config(const ga_config& other)
        :
        Pc(other.Pc),
        Pm(other.Pm),
        number_of_generations(other.number_of_generations),
        population_size(other.population_size),
        r1(other.r1)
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
        return *this;
    }
};

class ga_toolbox
{
    chromosome_representation_enum chromo;
    selection_method* selection;
    CrossoverStrategy* crossover;
    mutation_method* mutation;
    replacement_method* replacement;
    std::function<double(const int&)> fitness_function = nullptr;
    std::function<bool(const chromosome_representation&)> feasibility = nullptr;
    ga_config config;

    std::vector<chromosome_representation>* population;

    bool is_feasible(const std::function<bool(const chromosome_representation&)>& feasibility);
    double measure_fitness(const int& sol) const;

public:
    ga_toolbox(chromosome_representation_enum c, std::vector<chromosome_representation>* population,
               const ga_config& config);

    void init_fitness_function(const std::function<double(const chromosome_representation&)>& fitness);

    void set_chromosome_representation(chromosome_representation_enum c);
    void set_selection_method(selection_method* s);
    void set_crossover_method(CrossoverStrategy* x);
    void set_mutation_method(mutation_method* m);
    void set_replacement_method(replacement_method* r);

    ~ga_toolbox()
    {
        delete selection;
        delete mutation;
        delete crossover;
        delete replacement;
    }
};

#endif
