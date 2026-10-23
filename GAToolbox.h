#ifndef PROJECT_GATOOLBOX_H
#define PROJECT_GATOOLBOX_H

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
    float Pc; // Probability of crossover.
    float Pm; // Probability of mutation, controlled by ga_toolbox::run().
    int number_of_generations;
    int population_size;
    int r1; // Number of crossover points used by crossover implementations if applicable.
    bool is_max;
    // Stop after this many consecutive generations without improvement.
    int max_no_improvement;
    // Optional target-fitness stopping condition.
    bool use_target_fitness;
    double target_fitness;

    ga_config(
        float pc = .8,
        float pm = .1,
        int number_of_generations = 300,
        int population_size = 100,
        int r1 = 3,
        bool is_max = true,
        int max_no_improvement = 50,
        bool use_target_fitness = false,
        double target_fitness = 0.0
    )
        : Pc(pc),
          Pm(pm),
          number_of_generations(number_of_generations),
          population_size(population_size),
          r1(r1),
          is_max(is_max),
          max_no_improvement(max_no_improvement),
          use_target_fitness(use_target_fitness),
          target_fitness(target_fitness)
    {
        if (Pc < 0.0f || Pc > 1.0f)
            throw std::invalid_argument("Pc must be between 0 and 1.");

        if (Pm < 0.0f || Pm > 1.0f)
            throw std::invalid_argument("Pm must be between 0 and 1.");

        if (number_of_generations < 0)
            throw std::invalid_argument("Number of generations cannot be negative.");

        if (population_size <= 0)
            throw std::invalid_argument("Population size must be positive.");

        if (r1 < 0)
            throw std::invalid_argument("r1 cannot be negative.");

        if (max_no_improvement <= 0)
            throw std::invalid_argument("max_no_improvement must be positive.");
    }
};

template <typename T>
class ga_toolbox
{
    selection_method<T>* selection = nullptr;
    CrossoverStrategy<T>* crossover = nullptr;
    mutation_method<T>* mutation = nullptr;
    replacement_method<T>* replacement = nullptr;

    std::function<double(const Chromosome<T>&)> fitness_function;
    std::function<bool(const Chromosome<T>&)> feasibility;

    ga_config config;
    std::vector<Chromosome<T>>* population;

    std::mt19937 generator{std::random_device{}()};
    std::uniform_real_distribution<double> probability{0.0, 1.0};

    double measure_fitness(const Chromosome<T>& chromosome) const;

public:
    ga_toolbox(std::vector<Chromosome<T>>* population,const ga_config& config);

    void init_fitness_function(const std::function<double(const Chromosome<T>&)>& fitness);

    void init_feasibility_function(const std::function<bool(const Chromosome<T>&)>& feasibility_fn);

    void set_selection_method(selection_method<T>* s);
    void set_crossover_method(CrossoverStrategy<T>* x);
    void set_mutation_method(mutation_method<T>* m);
    void set_replacement_method(replacement_method<T>* r);


    // Manual Tools
    Chromosome<T> select_parent();

    vector<Chromosome<T>> apply_crossover(const Chromosome<T>& parent1,const Chromosome<T>& parent2);

    void apply_mutation(Chromosome<T>& chromosome);

    double evaluate_fitness(const Chromosome<T>& chromosome) const;

    bool is_feasible(const Chromosome<T>& chromosome) const;

    vector<Chromosome<T>> apply_replacement(const vector<Chromosome<T>>& offspring,const vector<Chromosome<T>>& current_population,
        const vector<Chromosome<T>>& parents
    );

    // Runs the complete GA workflow and updates the population. (Automatic Run)
    Chromosome<T> run();

    ~ga_toolbox()
    {
        delete selection;
        delete mutation;
        delete crossover;
        delete replacement;
    }
};

#endif // PROJECT_GATOOLBOX_H
