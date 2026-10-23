#include "GAToolbox.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

template <typename T>
ga_toolbox<T>::ga_toolbox(std::vector<Chromosome<T>>* population,const ga_config& config)
    : config(config), population(population)
{
}

template <typename T>
double ga_toolbox<T>::measure_fitness(const Chromosome<T>& chromosome) const
{
    if (!fitness_function)
        throw std::runtime_error("Fitness function is not initialized.");

    return this->fitness_function(chromosome);
}

template <typename T>
void ga_toolbox<T>::init_feasibility_function(const std::function<bool(const Chromosome<T>&)>& feasibility_fn)
{
    this->feasibility = feasibility_fn;
}

template <typename T>
void ga_toolbox<T>::init_fitness_function(const std::function<double(const Chromosome<T>&)>& fitness)
{
    if (!fitness)
        throw std::invalid_argument("Fitness function cannot be empty.");

    fitness_function = fitness;
}

template <typename T>
void ga_toolbox<T>::set_selection_method(selection_method<T>* s)
{
    if (s == nullptr)
        throw std::invalid_argument("Selection method cannot be null.");

    if (selection != s)
    {
        delete selection;
        selection = s;
    }
}

template <typename T>
void ga_toolbox<T>::set_crossover_method(CrossoverStrategy<T>* x)
{
    if (x == nullptr)
        throw std::invalid_argument("Crossover method cannot be null.");

    if (crossover != x)
    {
        delete crossover;
        crossover = x;
    }
}

template <typename T>
void ga_toolbox<T>::set_mutation_method(mutation_method<T>* m)
{
    if (m == nullptr)
        throw std::invalid_argument("Mutation method cannot be null.");

    if (mutation != m)
    {
        delete mutation;
        mutation = m;
    }
}

template <typename T>
void ga_toolbox<T>::set_replacement_method(replacement_method<T>* r)
{
    if (r == nullptr)
        throw std::invalid_argument("Replacement method cannot be null.");

    if (replacement != r)
    {
        delete replacement;
        replacement = r;
    }
}

template <typename T>
Chromosome<T> ga_toolbox<T>::select_parent()
{
    if (!selection)
        throw runtime_error("Selection method is not initialized.");

    if (!population || population->empty())
        throw runtime_error("Population is empty or not initialized.");

    if (!fitness_function)
        throw runtime_error("Fitness function is not initialized.");

    return selection->select(*population,config.is_max);
}

template <typename T>
vector<Chromosome<T>> ga_toolbox<T>::apply_crossover(const Chromosome<T>& parent1,const Chromosome<T>& parent2)
{
    if (!crossover)
        throw runtime_error("Crossover method is not initialized.");

    if (probability(generator) < config.Pc)
        return crossover->makeCrossover(parent1, parent2);

    return {parent1, parent2};
}

template <typename T>
void ga_toolbox<T>::apply_mutation(Chromosome<T>& chromosome)
{
    if (!mutation)
        throw runtime_error("Mutation method is not initialized.");

    if (probability(generator) < config.Pm)
        mutation->mutate(chromosome);
}

template <typename T>
double ga_toolbox<T>::evaluate_fitness(const Chromosome<T>& chromosome) const
{
    return measure_fitness(chromosome);
}

template <typename T>
bool ga_toolbox<T>::is_feasible(const Chromosome<T>& chromosome) const
{
    return !feasibility || feasibility(chromosome);
}

template <typename T>
vector<Chromosome<T>> ga_toolbox<T>::apply_replacement(const vector<Chromosome<T>>& offspring,const vector<Chromosome<T>>& current_population,
    const vector<Chromosome<T>>& parents)
{
    if (!replacement)
        throw runtime_error("Replacement method is not initialized.");

    return replacement->replace(offspring,current_population,parents);
}

template <typename T>
Chromosome<T> ga_toolbox<T>::run()
{
    if (population == nullptr)
        throw runtime_error("Population is not initialized.");

    if (!fitness_function)
        throw runtime_error("Fitness function is not initialized.");

    if (!selection || !crossover || !mutation || !replacement)
        throw runtime_error("All GA operators must be initialized.");

    if (population->size() != config.population_size)
        throw invalid_argument(
            "Actual population size does not match configured population size."
        );

    // Evaluate the initial population.
    for (auto& chromosome : *population)
    {
        if (feasibility && !feasibility(chromosome))
            throw invalid_argument(
                "Initial population contains an infeasible chromosome."
            );

        chromosome.set_fitness(measure_fitness(chromosome));
    }

    // Initialize the best-so-far solution.
    Chromosome<T> best_solution = population->front();
    double best_so_far = best_solution.get_fitness();

    auto reached_target = [&](double fitness) -> bool
    {
        if (!config.use_target_fitness)
            return false;

        return config.is_max ? fitness >= config.target_fitness : fitness <= config.target_fitness;
    };

    if (reached_target(best_so_far))
        return best_solution;

    int generations_without_improvement = 0;

    for (int generation = 0;generation < config.number_of_generations;++generation)
    {
        const int required = replacement->getRequiredNumOffspring(population->size());

        if (required < 0)
            throw runtime_error(
                "Replacement strategy returned a negative offspring count."
            );

        if (required == 0)
            break;

        vector<Chromosome<T>> offspring;
        vector<Chromosome<T>> selected_parents;

        offspring.reserve(required);
        selected_parents.reserve(required);

        const int max_attempts = max(1000, required * 100);

        int attempts = 0;

        while (offspring.size() < required)
        {
            if (++attempts > max_attempts)
                throw runtime_error(
                    "Could not generate enough feasible offspring."
                );

            // Select two parents.
            Chromosome<T> parent1 = selection->select(*population,  config.is_max);
            Chromosome<T> parent2 = selection->select(*population,  config.is_max);
            vector<Chromosome<T>> children;

            // Apply crossover with probability Pc.
            if (probability(generator) < config.Pc)
            {
                children = crossover->makeCrossover(parent1, parent2);
            }
            else
            {
                children.push_back(parent1);
                children.push_back(parent2);
            }

            // Process generated children.
            for (int i = 0;i < children.size() && offspring.size() < required;++i)
            {
                Chromosome<T> child = children[i];
                if (probability(generator) < config.Pm)
                    mutation->mutate(child);

                // Reject infeasible offspring.
                if (feasibility && !feasibility(child))
                    continue;

                child.set_fitness(measure_fitness(child));

                offspring.push_back(child);

                selected_parents.push_back((i == 0) ? parent1 : parent2);
            }
        }

        // Generate the next population.
        vector<Chromosome<T>> next_population = replacement->replace(offspring,*population,selected_parents);

        if (next_population.size() != population->size()) throw runtime_error("Replacement strategy returned an invalid population size.");

        *population = move(next_population);

        // Update fitness values and find the best chromosome
        // in the current population.
        Chromosome<T> current_best = population->front();

        for (auto& chromosome : *population)
        {
            chromosome.set_fitness(measure_fitness(chromosome));

            const bool is_better = config.is_max ? chromosome.get_fitness() > current_best.get_fitness() : chromosome.get_fitness() < current_best.get_fitness();

            if (is_better)
                current_best = chromosome;
        }

        // Compare against the best solution found in any generation.
        const bool improved = config.is_max ? current_best.get_fitness() > best_so_far : current_best.get_fitness() < best_so_far;

        if (improved)
        {
            best_solution = current_best;
            best_so_far = current_best.get_fitness();
            generations_without_improvement = 0;
        }
        else
        {
            ++generations_without_improvement;
        }

        if (reached_target(best_so_far))
            break;

        if (generations_without_improvement >= config.max_no_improvement)
        {
            break;
        }
    }

    return best_solution;
}


template class ga_toolbox<int>;
template class ga_toolbox<bool>;
template class ga_toolbox<double>;
