// #include <iostream>
// #include <vector>
// #include "MultiPointCrossover.h"
//
// using namespace std;
//
// void printChromosome(const vector<int>& chromosome) {
//     for (int gene : chromosome) {
//         cout << gene << " ";
//     }
//     cout << '\n';
// }
//
// int main() {
//     vector<int> p1 = {1, 2, 3, 4, 5, 6, 7, 8};
//     vector<int> p2 = {8, 7, 6, 5, 4, 3, 2, 1};
//
//     // Number of crossover points
//     MultiPointCrossover crossover(1);
//
//     cout << "Parent 1: ";
//     printChromosome(p1);
//
//     cout << "Parent 2: ";
//     printChromosome(p2);
//
//     vector<vector<int>> children = crossover.makeCrossover(p1, p2);
//
//     cout << "\nChild 1: ";
//     printChromosome(children[0]);
//
//     cout << "Child 2: ";
//     printChromosome(children[1]);
//
//     return 0;
// }

#include <iostream>
#include <vector>
#include "OrderCrossover.h"

using namespace std;

void printChromosome(const vector<int> &chromosome) {
    cout << "[ ";
    for (int gene: chromosome) {
        cout << gene << " ";
    }
    cout << "]\n";
}

int main() {
    vector<int> p1 = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    vector<int> p2 = {9, 3, 7, 8, 2, 6, 5, 1, 4};

    OrderCrossover crossover;

    cout << "Parent 1: ";
    printChromosome(p1);

    cout << "Parent 2: ";
    printChromosome(p2);

    try {
        vector<vector<int> > children = crossover.makeCrossover(p1, p2);

        cout << "\nChild 1: ";
        printChromosome(children[0]);

        cout << "Child 2: ";
        printChromosome(children[1]);
    } catch (const exception &e) {
        cerr << "Error: " << e.what() << '\n';
    }

    return 0;
}
