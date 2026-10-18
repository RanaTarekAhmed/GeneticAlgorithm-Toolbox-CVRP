#include "GAToolbox.h"

ga_toolbox::ga_toolbox(chromosome_representation* chromo, selection_method* selection, crossover_method* crossover,
                       mutation_method* mutation, replacement_method* replacement, const float Pc, const float Rc) :
    chromo(chromo),
    selection(selection),
    crossover(crossover),
    mutation(mutation),
    replacement(replacement),
    Pc(Pc),
    Pm(Rc)
{
}
