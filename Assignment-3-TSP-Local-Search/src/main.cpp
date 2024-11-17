#include <iostream>
#include <vector>
#include <fstream>
#include <ctime>
#include "Heuristics.h"
#include "Utils.h"
#include<functional>
using namespace std;

int main() {
    srand(time(NULL));

    vector<string> filenames = {
        "a280.tsp", "berlin52.tsp", "bier127.tsp", "ch130.tsp", "ch150.tsp",
        "eil51.tsp", "eil76.tsp", "eil101.tsp", "kroA100.tsp", "kroB100.tsp",
        "kroC100.tsp", "kroD100.tsp", "kroE100.tsp", "lin105.tsp", "lin318.tsp",
        "pr76.tsp", "pr124.tsp", "pr144.tsp", "rat99.tsp", "rat195.tsp", "st70.tsp"
    };

    ofstream outFile("tsp_results.csv");
    outFile << "Filename,Heuristic,Initial Tour Length,Perturbative,Improved Tour Length,Improvement\n";

    for (const auto& filename : filenames) {
        cout << "Processing " << filename << endl;
        vector<City> cities = readTSPFile(filename);
        if (cities.empty()) {
            outFile << filename << ",Failed to read file,,,,\n";
            continue;
        }
        int n = cities.size();
        vector<vector<double>> distanceMatrix = computeDistanceMatrix(cities);

        vector<pair<string, function<Tour(vector<City>&, vector<vector<double>>&)>>> constructiveHeuristics = {
            {"Nearest Neighbour", nearestNeighbourHeuristic},
            {"Nearest Insertion", nearestInsertionHeuristic},
            {"Farthest Insertion", farthestInsertionHeuristic}
        };

        vector<pair<string, function<Tour(Tour&, vector<vector<double>>&)>>> perturbativeHeuristics = {
            {"2-opt", twoOpt},
            {"Node Swap", nodeSwap},
            {"Node Shift", nodeShift}
        };

        for (auto& ch : constructiveHeuristics) {
            Tour initialTour = ch.second(cities, distanceMatrix);
            double initialLength = initialTour.length;

            for (auto& ph : perturbativeHeuristics) {
                Tour improvedTour = ph.second(initialTour, distanceMatrix);
                double improvedLength = improvedTour.length;
                double improvement = initialLength - improvedLength;

                outFile << filename << "," << ch.first << "," << initialLength << ","
                        << ph.first << "," << improvedLength << "," << improvement << "\n";
            }
        }
    }

    outFile.close();
    cout << "Results written to tsp_results.csv" << endl;
    return 0;
}
