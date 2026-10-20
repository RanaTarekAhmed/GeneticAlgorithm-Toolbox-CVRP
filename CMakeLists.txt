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
)