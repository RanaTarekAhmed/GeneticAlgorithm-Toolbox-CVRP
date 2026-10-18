#include <iostream>
#include <vector>
#include "MultiPointCrossover.h"

using namespace std;

void printChromosome(const vector<int>& chromosome) {
    for (int gene : chromosome) {
        cout << gene << " ";
    }
    cout << '\n';
}

int main() {
    vector<vector<int>> representaion = {
        {1, 2, 3, 4, 5, 6, 7, 8},
        {8, 7, 6, 5, 4, 3, 2, 1},
        {1, 3, 5, 7, 2, 4, 6, 8},
        {8, 6, 4, 2, 7, 5, 3, 1}
    };

    double pc = 1.0;
    int r1 = 2;

    cout << "Original Population:\n";

    for (int i = 0; i < representaion.size(); i++) {
        cout << "Parent " << i + 1 << ": ";
        printChromosome(representaion[i]);
    }

    vector<vector<int>> result =
        multiPointCrossover(representaion, pc, r1);

    cout << "\nOffspring Population:\n";

    for (int i = 0; i < result.size(); i++) {
        cout << "Offspring " << i + 1 << ": ";
        printChromosome(result[i]);
    }

    return 0;
}