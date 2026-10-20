#include "GAToolbox.h"

int main()
{
    ga_toolbox tb({1, 2, 3, 6}, 15, 0.7, 0.01);
    tb.init_fitness_function([](const int& v)
    {
        return abs(v - 6);
    });
    tb.set_chromosome_representation(new binary_representation());
    tb.set_crossover_method(new multipoint_crossover_method());
    tb.set_mutation_method(new binary_mutation_method());
    tb.set_replacement_method(new full_replacement_method());
    tb.set_selection_method(new tournament_selection_method());
    return 0;
}
