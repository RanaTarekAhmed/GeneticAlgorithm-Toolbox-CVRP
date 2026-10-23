#include "CVRPDecoder.h"
#include <bits/stdc++.h>

using namespace std;

CVRPDecoder::CVRPDecoder(const CVRPData& data)
    : data(data)
{
    validateData();
}

void CVRPDecoder::validateData() const
{
    int nodeCount = data.demands.size();

    if (nodeCount < 2)
        throw std::invalid_argument("CVRP must contain a depot and at least one customer.");

    if (data.depot < 0 || data.depot >= nodeCount)
        throw std::invalid_argument("Invalid depot index.");

    if (data.distance_matrix.size() != nodeCount)
        throw std::invalid_argument("Distance matrix size must match the number of nodes.");

    for (auto& row : data.distance_matrix)
    {
        if (row.size() != nodeCount)
            throw std::invalid_argument("Distance matrix must be square.");

        for (int distance : row)
        {
            if (distance < 0)
                throw std::invalid_argument("Distances cannot be negative.");
        }
    }

    for (int demand : data.demands)
    {
        if (demand < 0) throw std::invalid_argument("Customer demands cannot be negative.");
    }

    if (data.vehicle_capacities.empty())throw std::invalid_argument("At least one vehicle is required.");

    for (int capacity : data.vehicle_capacities)
    {
        if (capacity < 0)
            throw std::invalid_argument("Vehicle capacities cannot be negative.");
    }

    if (data.demands[data.depot] != 0)
        throw std::invalid_argument("The depot demand must be zero.");
}

bool CVRPDecoder::isValidChromosome(const std::vector<int>& chromosome) const
{
    const int nodeCount = data.demands.size();
    const int n = data.customerCount();

    if (chromosome.size() != n)
        return false;

    vector<bool> visited(nodeCount, false);
    visited[data.depot] = true;

    for (int customer : chromosome)
    {
        if (customer < 0 || customer >= nodeCount)
            return false;

        // The depot must not appear as a gene.
        if (customer == data.depot)
            return false;
        // no repeated
        if (visited[customer])
            return false;

        visited[customer] = true;
    }

    return true;
}

CVRPSolution CVRPDecoder::decode(const vector<int>& chromosome) const
{
    CVRPSolution solution;

    if (!isValidChromosome(chromosome))
        return solution;
    int n = data.customerCount();
    int K = data.vehicleCount();

    long long stateCount = 1LL << n;
    long long fullMask = stateCount - 1;

    long long INF = 2e18;

    vector<long long> subsetDemand(stateCount, 0);

    vector<long long> routeCost(stateCount, 0);

    // Precompute demand and route cost for every subset.
    for (long long mask = 1; mask < stateCount; ++mask)
    {
        int lastPosition = -1;

        for (int i = n - 1; i >= 0; --i)
        {
            if (mask & (1LL << i))
            {
                lastPosition = i;
                break;
            }
        }

        long long previousMask = mask ^ (1LL << lastPosition);

        int lastCustomer = chromosome[lastPosition];

        subsetDemand[mask] = subsetDemand[previousMask] + data.demands[lastCustomer];

        if (previousMask == 0)
        {
            routeCost[mask] = data.distance_matrix[data.depot][lastCustomer] + data.distance_matrix[lastCustomer][data.depot];
        }
        else
        {
            int previousLastPosition = -1;

            for (int i = lastPosition - 1; i >= 0; --i)
            {
                if (previousMask & (1LL << i))
                {
                    previousLastPosition = i;
                    break;
                }
            }

            int previousLastCustomer = chromosome[previousLastPosition];

            routeCost[mask] = routeCost[previousMask]
                - data.distance_matrix[previousLastCustomer][data.depot]
                + data.distance_matrix[previousLastCustomer][lastCustomer]
                + data.distance_matrix[lastCustomer][data.depot];
        }
    }
    vector<unordered_map<long long, long long>> memo(K + 1);

    // choice[k][mask] = subset assigned to vehicle k.
    vector<unordered_map<long long, long long>> choice(K + 1);

    // Recursive DP.
    function<long long(int, long long)> solve =
        [&](int k, long long mask) -> long long
    {
        if (mask == 0)
            return 0;

        if (k == 0)
            return INF;

         auto cached = memo[k].find(mask);

        if (cached != memo[k].end())
            return cached->second;

        long long bestCost = INF;
        long long bestSubset = 0;

        for (long long subset = mask;;subset = (subset - 1) & mask)
        {
            if (subsetDemand[subset] <= data.vehicle_capacities[k - 1])
            {
                long long remaining = mask ^ subset;

                long long previousCost = solve(k - 1, remaining);

                if (previousCost != INF)
                {
                    long long candidate = previousCost + routeCost[subset];

                    if (candidate < bestCost)
                    {
                        bestCost = candidate;
                        bestSubset = subset;
                    }
                }
            }

            if (subset == 0)
                break;
        }

        memo[k][mask] = bestCost;

        if (bestCost != INF)
            choice[k][mask] = bestSubset;

        return bestCost;
    };

    long long bestCost = solve(K, fullMask);

    if (bestCost == INF)
        return solution;

    solution.feasible = true;
    solution.total_distance = bestCost;

    long long remaining = fullMask;

    for (int k = K; k >= 1 && remaining != 0; --k)
    {
        const auto selected = choice[k].find(remaining);

        if (selected == choice[k].end())
            return CVRPSolution{};

        const long long routeMask = selected->second;

        if (routeMask == 0)
            continue;

        vector<int> route;
        route.push_back(data.depot);

        int routeLoad = 0;

        for (int i = 0; i < n; ++i)
        {
            if (routeMask & (1LL << i))
            {
                int customer = chromosome[i];

                route.push_back(customer);
                routeLoad += data.demands[customer];
            }
        }

        route.push_back(data.depot);

        solution.routes.push_back(route);
        solution.route_loads.push_back(routeLoad);
        solution.route_distances.push_back(routeCost[routeMask]);

        remaining ^= routeMask;
    }

    reverse(solution.routes.begin(), solution.routes.end());

    reverse(solution.route_loads.begin(), solution.route_loads.end());

    reverse(solution.route_distances.begin(),solution.route_distances.end());

    return solution;
}
