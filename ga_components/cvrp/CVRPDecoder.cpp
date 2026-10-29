#include "CVRPDecoder.h"
#include <functional>
#include <stdexcept>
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

    const int n = data.customerCount();
    const int K = data.vehicleCount();
    const int depot = data.depot;

    const long long INF = 2e18;

    // Prefix sums for demands.
    vector<long long> prefixDemand(n + 1, 0);
    for (int i = 0; i < n; ++i)
    {
        prefixDemand[i + 1] = prefixDemand[i] + data.demands[chromosome[i]];
    }

    vector<vector<long long>> routeCost(n + 1, vector<long long>(n + 1, 0));

    for (int start = 0; start < n; ++start)
    {
        long long cost = 0;

        for (int end = start + 1; end <= n; ++end)
        {
            int customer = chromosome[end - 1];

            if (end == start + 1)
            {
                cost = data.distance_matrix[depot][customer] + data.distance_matrix[customer][depot];
            }
            else
            {
                int previousCustomer = chromosome[end - 2];

                cost = cost - data.distance_matrix[previousCustomer][depot]
                    + data.distance_matrix[previousCustomer][customer]
                    + data.distance_matrix[customer][depot];
            }

            routeCost[start][end] = cost;
        }
    }

    vector<vector<long long>> memo(K + 1, vector<long long>(n + 1, -1));

    vector<vector<int>> choice(K + 1, vector<int>(n + 1, -1));
    // k = 3 , n = 10;
    // choice[3][10] = 7;
    // choice[2][6] = 4;
    // choice[1][3] = 1;
    function<long long(int, int)> solve = [&](int k, int i) -> long long
    {
        if (i == 0)
            return 0;

        if (k == 0)
            return INF;

        if (memo[k][i] != -1) return memo[k][i];
        //solve(3,10);
        //solve(2,10);
        long long bestCost = solve(k - 1, i);
        int bestStart = -1;
        //[1,2,3,4,5,6,7,8,9,10]
        //[1,3,6,10,15,21,28,36,45,55]
        for (int j = i - 1; j >= 0; --j)
        {
            long long demand = prefixDemand[i] - prefixDemand[j];

            if (demand > data.vehicle_capacities[k - 1])
                break;

            long long previousCost = solve(k - 1, j);

            if (previousCost == INF)
                continue;

            long long candidate = previousCost + routeCost[j][i];

            if (candidate < bestCost)
            {
                bestCost = candidate;
                bestStart = j;
            }
        }
        memo[k][i] = bestCost;
        choice[k][i] = bestStart;
        return bestCost;
    };

    long long bestCost = solve(K, n);

    if (bestCost == INF)
        return solution;

    solution.feasible = true;
    solution.total_distance = bestCost;

    int i = n;
    //[1,2,3,4,5,6,7,8,9,10]
    //[1,3,6,10,15,21,28,36,45,55]
    for (int k = K; k >= 1 && i > 0; --k)
    {
        int j = choice[k][i];

        if (j == -1)
            continue;

        vector<int> route;
        route.push_back(depot);

        int routeLoad = 0;

        for (int p = j; p < i; ++p)
        {
            int customer = chromosome[p];

            route.push_back(customer);
            routeLoad += data.demands[customer];
        }

        route.push_back(depot);

        solution.routes.push_back(route);
        solution.route_loads.push_back(routeLoad);
        solution.route_distances.push_back(routeCost[j][i]);

        i = j;
    }

    reverse(solution.routes.begin(), solution.routes.end());
    reverse(solution.route_loads.begin(), solution.route_loads.end());
    reverse(solution.route_distances.begin(),solution.route_distances.end());

    return solution;
}
