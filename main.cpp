
#include <algorithm>
#include <chrono>
#include <functional>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>
#include <limits>

#include "GAToolbox.h"

#include "ga_components/chromosome_representation_methods/Chromosome.h"
#include "ga_components/cvrp/CVRPData.h"
#include "ga_components/cvrp/CVRPDecoder.h"

#include "ga_components/selection_methods/tournament_selection/tournament_selection_method.h"
#include "ga_components/selection_methods/rank_selection/rank_selection_method.h"
#include "ga_components/selection_methods/roulette_wheel_selection/roulette_wheel_selection_method.h"

#include "ga_components/crossover_methods/order_one_crossover/OrderCrossover.h"
#include "ga_components/mutation_methods/integer_mutation/integer_mutation_method.h"

#include "ga_components/replacement_methods/generational_replacement_method/generational_replacement_method.h"
#include "ga_components/replacement_methods/elitist_replacement_method/elitist_replacement_method.h"

using namespace std;
using namespace std::chrono;

CVRPData createCVRPData()
{
    CVRPData data;
    data.depot = 0;

    data.demands = {
        0, 1, 1, 2, 4, 2, 4, 8, 8,
        1, 2, 1, 2, 4, 4, 8, 8
    };

    data.vehicle_capacities = {15, 15, 15, 15};

    data.distance_matrix = {
        {0,548,776,696,582,274,502,194,308,194,536,502,388,354,468,776,662},
        {548,0,684,308,194,502,730,354,696,742,1084,594,480,674,1016,868,1210},
        {776,684,0,992,878,502,274,810,468,742,400,1278,1164,1130,788,1552,754},
        {696,308,992,0,114,650,878,502,844,890,1232,514,628,822,1164,560,1358},
        {582,194,878,114,0,536,764,388,730,776,1118,400,514,708,1050,674,1244},
        {274,502,502,650,536,0,228,308,194,240,582,776,662,628,514,1050,708},
        {502,730,274,878,764,228,0,536,194,468,354,1004,890,856,514,1278,480},
        {194,354,810,502,388,308,536,0,342,388,730,468,354,320,662,742,856},
        {308,696,468,844,730,194,194,342,0,274,388,810,696,662,320,1084,514},
        {194,742,742,890,776,240,468,388,274,0,342,536,422,388,274,810,468},
        {536,1084,400,1232,1118,582,354,730,388,342,0,878,764,730,388,1152,354},
        {502,594,1278,514,400,776,1004,468,810,536,878,0,114,308,650,274,844},
        {388,480,1164,628,514,662,890,354,696,422,764,114,0,194,536,388,730},
        {354,674,1130,822,708,628,856,320,662,388,730,308,194,0,342,422,536},
        {468,1016,788,1164,1050,514,514,662,320,274,388,650,536,342,0,764,194},
        {776,868,1552,560,674,1050,1278,742,1084,810,1152,274,388,422,764,0,798},
        {662,1210,754,1358,1244,708,480,856,514,468,354,844,730,536,194,798,0}
    };

    return data;
}

vector<Chromosome<int>> createInitialPopulation(int populationSize,int customerCount,mt19937& rng)
{
    vector<Chromosome<int>> population;
    population.reserve(populationSize);

    vector<int> customers(customerCount);
    iota(customers.begin(), customers.end(), 1);

    for (int i = 0; i < populationSize; ++i)
    {
        shuffle(customers.begin(), customers.end(), rng);
        population.emplace_back(customers);
    }

    return population;
}

void printSolution(const CVRPSolution& solution,const CVRPData& data)
{
    if (!solution.feasible)
    {
        cout << "No feasible solution found.\n";
        return;
    }

    long long totalDistance = 0;
    int totalLoad = 0;

    cout << "\nObjective: " << solution.total_distance << '\n';

    for (int i = 0; i < solution.routes.size(); ++i)
    {
        const vector<int>& route = solution.routes[i];

        if (route.size() <= 2)
            continue;

        cout << "Route for vehicle " << i << ":\n";

        long long routeDistance = 0;
        int routeLoad = 0;

        for (int j = 0; j + 1 < route.size(); ++j)
        {
            int node = route[j];

            routeLoad += data.demands[node];

            cout << " " << node << " Load(" << routeLoad << ") -> ";

            routeDistance += data.distance_matrix[node][route[j + 1]];
        }

        cout << route.back() << '\n';

        cout << "Distance of the route: " << routeDistance << "m\n";

        cout << "Load of the route: " << routeLoad << "\n\n";

        totalDistance += routeDistance;
        totalLoad += routeLoad;
    }
    cout << "Total Distance of all routes: " << totalDistance << "m\n";

    cout << "Total Load of all routes: " << totalLoad << '\n';
}

struct Experiment
{
    string selectionName;
    string replacementName;

    function<void(ga_toolbox<int>&)> setSelection;

    function<void(ga_toolbox<int>&, const function<double(const Chromosome<int>&)>&)> setReplacement;
};

struct ExperimentResult
{
    string selectionName;
    string replacementName;

    double bestDistance = numeric_limits<double>::max();
    double averageDistance = 0.0;
    double worstDistance = 0.0;
    double averageSeconds = 0.0;
    int feasibleRuns = 0;
    vector<int> bestGenes;
};


ExperimentResult runExperiment(const Experiment& experiment,CVRPData& data,int populationSize,int generations,int numberOfRuns,
    float crossoverProbability,float mutationProbability)
{
    ExperimentResult result;
    result.selectionName = experiment.selectionName;
    result.replacementName = experiment.replacementName;

    double distanceSum = 0.0;
    double totalSeconds = 0.0;
    double worstDistance = 0.0;

    for (int run = 0; run < numberOfRuns; ++run)
    {
        CVRPDecoder decoder(data);
        mt19937 rng(random_device{}());

        vector<Chromosome<int>> population = createInitialPopulation(populationSize,data.customerCount(),rng);

        ga_config config(crossoverProbability,mutationProbability,generations,populationSize,2,false,generations + 1);

        const function<double(const Chromosome<int>&)> fitnessFunction = [&decoder](const Chromosome<int>& chromosome) -> double
        {
            vector<int> genes = chromosome.get_genes();
            CVRPSolution solution = decoder.decode(genes);

            if (!solution.feasible)
                return 2e18;

            return solution.total_distance;
        };

        const function<bool(const Chromosome<int>&)> feasibilityFunction = [&decoder](const Chromosome<int>& chromosome) -> bool
        {
            vector<int> genes = chromosome.get_genes();
            return decoder.isValidChromosome(genes);
        };

        double runDistance = 2e18;
        vector<int> runBestGenes;

        const auto start = steady_clock::now();
        {
            ga_toolbox<int> toolbox(&population, config);

            toolbox.init_fitness_function(fitnessFunction);
            toolbox.init_feasibility_function(feasibilityFunction);

            experiment.setSelection(toolbox);

            toolbox.set_crossover_method(new OrderCrossover<int>());

            toolbox.set_mutation_method(new integer_mutation_method());

            experiment.setReplacement(toolbox, fitnessFunction);

            const Chromosome<int> best = toolbox.run();

            vector<int> genes = best.get_genes();
            CVRPSolution solution = decoder.decode(genes);

            if (solution.feasible)
            {
                runDistance = solution.total_distance;
                runBestGenes = genes;
                ++result.feasibleRuns;
            }
        }

        const auto finish = steady_clock::now();

        totalSeconds += duration<double>(finish - start).count();
        distanceSum += runDistance;
        worstDistance = max(worstDistance, runDistance);

        if (!runBestGenes.empty() &&
            runDistance < result.bestDistance)
        {
            result.bestDistance = runDistance;
            result.bestGenes = runBestGenes;
        }

        cout << "  Run " << run + 1 << "/" << numberOfRuns << " | Distance: ";

        if (runDistance >= 2e18)
            cout << "No feasible solution";
        else
            cout << runDistance;

        cout << '\n';
    }

    result.averageDistance = distanceSum / numberOfRuns;
    result.worstDistance = worstDistance;
    result.averageSeconds = totalSeconds / numberOfRuns;

    return result;
}

int main()
{
    try
    {
        CVRPData data = createCVRPData();

        const int populationSize = 100;
        const int generations = 500;
        const int numberOfRuns = 3;

        const float crossoverProbability = 0.85f;
        const float mutationProbability = 0.1f;

        vector<Experiment> experiments;

        experiments.push_back({"Tournament","Generational",
            [](ga_toolbox<int>& toolbox)
            {
                toolbox.set_selection_method(
                    new tournament_selection_method<int>()
                );
            },

            [](ga_toolbox<int>& toolbox,
               const function<double(const Chromosome<int>&)>&)
            {
                toolbox.set_replacement_method(
                    new generational_replacement_method<int>()
                );
            }
        });

        experiments.push_back({"Rank","Generational",
            [](ga_toolbox<int>& toolbox)
            {
                toolbox.set_selection_method(
                    new rank_selection_method<int>()
                );
            },

            [](ga_toolbox<int>& toolbox,
               const function<double(const Chromosome<int>&)>&)
            {
                toolbox.set_replacement_method(
                    new generational_replacement_method<int>()
                );
            }
        });

        experiments.push_back({"Roulette Wheel","Generational",
            [](ga_toolbox<int>& toolbox)
            {
                toolbox.set_selection_method(
                    new roulette_wheel_selection_method<int>()
                );
            },

            [](ga_toolbox<int>& toolbox,
               const function<double(const Chromosome<int>&)>&)
            {
                toolbox.set_replacement_method(
                    new generational_replacement_method<int>()
                );
            }
        });

        experiments.push_back({"Tournament","Elitist",
            [](ga_toolbox<int>& toolbox)
            {
                toolbox.set_selection_method(
                    new tournament_selection_method<int>()
                );
            },

            [](ga_toolbox<int>& toolbox,
               const function<double(const Chromosome<int>&)>& fitness)
            {
                toolbox.set_replacement_method(
                    new elitist_replacement_method<int>(false,2)
                );
            }
        });

        experiments.push_back({"Rank","Elitist",
            [](ga_toolbox<int>& toolbox)
            {
                toolbox.set_selection_method(
                    new rank_selection_method<int>()
                );
            },

            [](ga_toolbox<int>& toolbox,
               const function<double(const Chromosome<int>&)>& fitness)
            {
                toolbox.set_replacement_method(
                    new elitist_replacement_method<int>(false,2)
                );
            }
        });

        experiments.push_back({"Roulette Wheel","Elitist",
            [](ga_toolbox<int>& toolbox)
            {
                toolbox.set_selection_method(
                    new roulette_wheel_selection_method<int>()
                );
            },

            [](ga_toolbox<int>& toolbox,
               const function<double(const Chromosome<int>&)>& fitness)
            {
                toolbox.set_replacement_method(
                    new elitist_replacement_method<int>(false,2)
                );
            }
        });

        cout << "========== CVRP GENETIC ALGORITHM ==========\n";
        cout << "Customers: " << data.customerCount() << '\n';
        cout << "Vehicles: " << data.vehicleCount() << '\n';
        cout << "Capacity per vehicle: 15\n";
        cout << "Population size: " << populationSize << '\n';
        cout << "Maximum generations: " << generations << '\n';
        cout << "Independent runs per configuration: " << numberOfRuns << "\n";

        vector<ExperimentResult> results;

        for (int i = 0; i < experiments.size(); ++i)
        {
            const Experiment& experiment = experiments[i];

            cout << "\n\n============================================\n";
            cout << "EXPERIMENT " << i + 1 << " OF " << experiments.size() << '\n';
            cout << "Selection: " << experiment.selectionName << '\n';
            cout << "Replacement: " << experiment.replacementName << '\n';
            cout << "============================================\n";

            ExperimentResult result = runExperiment(experiment,data,populationSize,generations,numberOfRuns,crossoverProbability,
                mutationProbability);

            cout << "\n---------- EXPERIMENT SUMMARY ----------\n";
            cout << "Selection: " << result.selectionName << '\n';
            cout << "Replacement: " << result.replacementName << '\n';
            cout << "Best distance: ";
            if (result.bestGenes.empty())
                cout << "No feasible solution";
            else
                cout << result.bestDistance;
            cout << '\n';

            cout << "Average distance: " << result.averageDistance << '\n';

            cout << "Worst distance: " << result.worstDistance << '\n';

            cout << "Feasible runs: " << result.feasibleRuns << '/' << numberOfRuns << '\n';

            cout << "Average runtime: " << result.averageSeconds << " seconds\n";

            cout << "\n---------- BEST SOLUTION FOR THIS EXPERIMENT ----------\n";

            if (!result.bestGenes.empty())
            {
                CVRPDecoder decoder(data);
                vector<int> genes = result.bestGenes;
                CVRPSolution solution = decoder.decode(genes);

                printSolution(solution, data);
            }
            else
            {
                cout << "No feasible solution to display.\n";
            }

            results.push_back(result);

            if (i + 1 < experiments.size())
            {
                cout << "\nExperiment " << i + 1 << " completed.\n";
                cout << "Press Enter to run experiment " << i + 2 << "...";
                cin.get();
            }
        }

        const ExperimentResult* overallBest = nullptr;

        for (const ExperimentResult& result : results)
        {
            if (result.bestGenes.empty())
                continue;

            if (overallBest == nullptr || result.bestDistance < overallBest->bestDistance)
            {
                overallBest = &result;
            }
        }

        cout << "\n\n========== OVERALL BEST SOLUTION ==========\n";

        if (overallBest != nullptr)
        {
            cout << "Selection: " << overallBest->selectionName << '\n';
            cout << "Replacement: " << overallBest->replacementName << '\n';

            CVRPDecoder decoder(data);
            vector<int> genes = overallBest->bestGenes;
            CVRPSolution solution = decoder.decode(genes);

            printSolution(solution, data);
        }
        else
        {
            cout << "No feasible solution was found in any experiment.\n";
        }

        cout << "\nAll experiments completed.\n";
        return 0;
    }
    catch (const exception& ex)
    {
        cerr << "\nERROR: " << ex.what() << '\n';
        return 1;
    }
}
