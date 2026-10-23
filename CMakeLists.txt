cmake_minimum_required(VERSION 3.20)

project(GeneticAlgorithm_Toolbox LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(GeneticAlgorithm_Toolbox
        main.cpp
        GAToolbox.cpp
        ga_components/crossover_methods/order_one_crossover/OrderCrossover.cpp
        ga_components/crossover_methods/multipoint_crossover/MultiPointCrossover.h
        ga_components/crossover_methods/multipoint_crossover/MultiPointCrossover.cpp
        ga_components/chromosome_representation_methods/Chromosome.h
        ga_components/mutation_methods/binary_mutation/binary_mutation_method.h
        ga_components/mutation_methods/binary_mutation/binary_mutation_method.cpp
        ga_components/mutation_methods/floating-point_mutation/floating_point_mutation_method.h
        ga_components/mutation_methods/floating-point_mutation/floating_point_mutation_method.cpp
        ga_components/mutation_methods/integer_mutation/integer_mutation_method.h
        ga_components/mutation_methods/integer_mutation/integer_mutation_method.cpp
        ga_components/replacement_methods/generational_replacement_method/generational_replacement_method.cpp
        ga_components/selection_methods/roulette_wheel_selection/roulette_wheel_selection_method.h
        ga_components/selection_methods/roulette_wheel_selection/roulette_wheel_selection_method.cpp
        ga_components/selection_methods/tournament_selection/tournament_selection_method.h
        ga_components/selection_methods/tournament_selection/tournament_selection_method.cpp
        ga_components/replacement_methods/steady_state_replacement_method/steady_state_replacement_method.h
        ga_components/replacement_methods/steady_state_replacement_method/steady_state_replacement_method.cpp
        ga_components/replacement_methods/elitist_replacement_method/elitist_replacement_method.h
        ga_components/replacement_methods/elitist_replacement_method/elitist_replacement_method.cpp
        ga_components/selection_methods/rank_selection/rank_method.cpp
        ga_components/cvrp/CVRPData.h
        ga_components/cvrp/CVRPDecoder.h
        ga_components/cvrp/CVRPDecoder.cpp
)