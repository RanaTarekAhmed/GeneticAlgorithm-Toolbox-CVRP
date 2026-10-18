#ifndef PROJECT_GAToolbox_H
#define PROJECT_GAToolbox_H

#include "ga_components\chromosome_representation\chromosome_representation.h"
#include "ga_components\crossover_methods\crossover_method.h"
#include "ga_components\mutation_methods\mutation_method.h"
#include "ga_components\replacement_methods\replacement_method.h"
#include "ga_components\selection_methods\selection_method.h"

class ga_toolbox
{
    chromosome_representation* chromo;
    selection_method* selection;
    crossover_method* crossover;
    mutation_method* mutation;
    replacement_method* replacement;
    float Pc;
    float Pm;
    int P0;

public:
    ga_toolbox(chromosome_representation* chromo, selection_method* selection, crossover_method* crossover,
               mutation_method* mutation, replacement_method* replacement, float Pc, float Rc);
};

#endif
