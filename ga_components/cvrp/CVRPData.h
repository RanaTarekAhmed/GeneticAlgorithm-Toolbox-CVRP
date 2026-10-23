
#ifndef GENETICALGORITHM_TOOLBOX_CVRPDATA_H
#define GENETICALGORITHM_TOOLBOX_CVRPDATA_H
using namespace std;
#include <vector>

struct CVRPData
{
    vector<vector<int>> distance_matrix;
    vector<int> demands;
    vector<int> vehicle_capacities;
    int depot = 0;

    int customerCount() const
    {
        return demands.size() - 1;
    }

    int vehicleCount() const
    {
        return vehicle_capacities.size();
    }
};

struct CVRPSolution
{
    bool feasible = false;
    long long total_distance = 0;

    // Each route includes the depot at the beginning and end.
    vector<vector<int>> routes;
    vector<int> route_loads;
    vector<long long> route_distances;
};

#endif //GENETICALGORITHM_TOOLBOX_CVRPDATA_H