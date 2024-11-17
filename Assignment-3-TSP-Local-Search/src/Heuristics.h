#ifndef HEURISTICS_H
#define HEURISTICS_H

#include <vector>
#include "Utils.h"
using namespace std;
// Constructive Heuristics
Tour nearestNeighbourHeuristic(const vector<City>& cities, const vector<vector<double>>& distanceMatrix);
Tour nearestInsertionHeuristic(const vector<City>& cities, const vector<vector<double>>& distanceMatrix);
Tour farthestInsertionHeuristic(const vector<City>& cities, const vector<vector<double>>& distanceMatrix);

// Perturbative Heuristics
Tour twoOpt(const Tour& tour, const vector<vector<double>>& distanceMatrix);
Tour nodeSwap(const Tour& tour, const vector<vector<double>>& distanceMatrix);
Tour nodeShift(const Tour& currentTour, const vector<vector<double>>& distanceMatrix) ;
#endif
