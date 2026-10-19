cmake_minimum_required(VERSION 4.3)
project(crossover)

set(CMAKE_CXX_STANDARD 20)

add_executable(crossover main.cpp
        MultiPointCrossover.cpp
        MultiPointCrossover.h
        CrossoverStrategy.h
        OrderCrossover.cpp
        OrderCrossover.h)
