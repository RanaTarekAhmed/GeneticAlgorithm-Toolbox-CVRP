#ifndef PROJECT_GAToolbox_H
#define PROJECT_GAToolbox_H

#include <functional>
#include <random>
#include <vector>

#include "ga_components\chromosome_representation_methods\chromosome_representation.h"
#include "ga_components\chromosome_representation_methods\binary_method\binary_representation.h"
#include "ga_components\crossover_methods\crossover_method.h"
#include "ga_components\crossover_methods\multipoint_crossover\multipoint_crossover_method.h"
#include "ga_components\mutation_methods\mutation_method.h"
#include "ga_components\mutation_methods\binary_mutation\binary_mutation_method.h"
#include "ga_components\replacement_methods\replacement_method.h"
#include "ga_components\replacement_methods\full_replacement\full_replacement_method.h"
#include "ga_components\selection_methods\selection_method.h"
#include "ga_components\selection_methods\tournament_selection\tournament_selection_method.h"

class ga_toolbox
{
    chromosome_representation* chromo = new binary_representation();
    selection_method* selection = new tournament_selection_method();
    crossover_method* crossover = new multipoint_crossover_method();
    mutation_method* mutation = new binary_mutation_method();
    replacement_method* replacement = new full_replacement_method();
    std::function<double(const int&)> fitness_function = nullptr;
    float Pc;
    float Pm;
    std::vector<chromosome_representation> population;
    int number_of_generations;
    int population_size;

    bool is_feasible();
    double measure_fitness(const int& sol) const;

public:
    ga_toolbox(chromosome_representation* c, int n_generations = 10, float Pc = 0.7,
               float Pm = 0.01);

    void init_fitness_function(const std::function<double(const chromosome_representation&)>& fitness);

    void set_chromosome_representation(chromosome_representation* c);
    void set_selection_method(selection_method* s);
    void set_crossover_method(crossover_method* x);
    void set_mutation_method(mutation_method* m);
    void set_replacement_method(replacement_method* r);

    ~ga_toolbox()
    {
        delete chromo;
        delete selection;
        delete mutation;
        delete crossover;
        delete replacement;
    }
};

#endif
