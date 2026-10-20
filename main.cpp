#include "GAToolbox.h"

int main()
{
    ga_toolbox tb(new binary_representation(), 15, 0.7, 0.01);
    tb.set_crossover_method(new multipoint_crossover_method());
    tb.set_mutation_method(new binary_mutation_method());
    tb.set_replacement_method(new full_replacement_method());
    tb.set_selection_method(new tournament_selection_method());
    return 0;
}
