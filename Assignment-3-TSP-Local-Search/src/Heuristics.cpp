#include "Heuristics.h"
#include <limits>
#include <algorithm>
#include <random>
#include<iostream>
using namespace std;

Tour nearestNeighbourHeuristic(const vector<City>& cities, const vector<vector<double>>& distanceMatrix) {
    int n = cities.size();
    vector<bool> visited(n, false);
    Tour tour;
    tour.sequence.push_back(0);
    visited[0] = true;

    for (int i = 0; i < n - 1; ++i) {
        int last = tour.sequence.back();
        double minDist = numeric_limits<double>::max();
        int nextCity = -1;

        for (int j = 0; j < n; ++j) {
            if (!visited[j] && distanceMatrix[last][j] < minDist) {
                minDist = distanceMatrix[last][j];
                nextCity = j;
            }
        }

        tour.sequence.push_back(nextCity);
        visited[nextCity] = true;
    }

   
    tour.sequence.push_back(tour.sequence[0]);
    tour.length = calculateTourLength(tour.sequence, distanceMatrix);

    return tour;
}


Tour nearestInsertionHeuristic(const vector<City>& cities, const vector<vector<double>>& distanceMatrix) {
    int n = cities.size();
    vector<int> unvisited;
    for (int i = 0; i < n; ++i) unvisited.push_back(i);

    Tour tour;
    tour.sequence.push_back(0);
    tour.sequence.push_back(0);

    unvisited.erase(unvisited.begin());

    
    while (!unvisited.empty()) {
       
        double minDist = numeric_limits<double>::max();
        int nearestCity = -1;
        int position = -1;

        for (int u : unvisited) {
            for (size_t i = 0; i < tour.sequence.size() - 1; ++i) {
                int cityA = tour.sequence[i];
                int cityB = tour.sequence[i + 1];
                double dist = distanceMatrix[cityA][u] + distanceMatrix[u][cityB] - distanceMatrix[cityA][cityB];
                if (dist < minDist) {
                    minDist = dist;
                    nearestCity = u;
                    position = i + 1;
                }
            }
        }

        tour.sequence.insert(tour.sequence.begin() + position, nearestCity);
        unvisited.erase(find(unvisited.begin(), unvisited.end(), nearestCity));
    }

    tour.length = calculateTourLength(tour.sequence, distanceMatrix);
    return tour;
}


Tour farthestInsertionHeuristic(const vector<City>& cities, const vector<vector<double>>& distanceMatrix) {
    int n = cities.size();
    vector<int> unvisited;
    for (int i = 0; i < n; ++i) unvisited.push_back(i);

   
    Tour tour;
    tour.sequence.push_back(0);
    tour.sequence.push_back(0); 

    unvisited.erase(unvisited.begin());

  
    while (!unvisited.empty()) {
       
        double maxMinDist = -1;
        int farthestCity = -1;
        int position = -1;

        for (int u : unvisited) {
            double minDistToTour = numeric_limits<double>::max();
            for (int v : tour.sequence) {
                double dist = distanceMatrix[u][v];
                if (dist < minDistToTour) {
                    minDistToTour = dist;
                }
            }
            if (minDistToTour > maxMinDist) {
                maxMinDist = minDistToTour;
                farthestCity = u;
            }
        }

        
        double minIncrease = numeric_limits<double>::max();
        int bestPosition = -1;

        for (size_t i = 0; i < tour.sequence.size() - 1; ++i) {
            int cityA = tour.sequence[i];
            int cityB = tour.sequence[i + 1];
            double dist = distanceMatrix[cityA][farthestCity] + distanceMatrix[farthestCity][cityB] - distanceMatrix[cityA][cityB];
            if (dist < minIncrease) {
                minIncrease = dist;
                bestPosition = i + 1;
            }
        }

        tour.sequence.insert(tour.sequence.begin() + bestPosition, farthestCity);
        unvisited.erase(find(unvisited.begin(), unvisited.end(), farthestCity));
    }

    tour.length = calculateTourLength(tour.sequence, distanceMatrix);
    return tour;
}




Tour twoOpt(const Tour& initialTour, const vector<vector<double>>& distanceMatrix) {
    Tour tour = initialTour;
    int n = tour.sequence.size();

    bool improvement = true;
    while (improvement) {
        improvement = false;
        for (int i = 1; i < n - 2; ++i) {
            for (int k = i + 1; k < n - 1; ++k) {
                double delta = -distanceMatrix[tour.sequence[i - 1]][tour.sequence[i]]
                               - distanceMatrix[tour.sequence[k]][tour.sequence[k + 1]]
                               + distanceMatrix[tour.sequence[i - 1]][tour.sequence[k]]
                               + distanceMatrix[tour.sequence[i]][tour.sequence[k + 1]];
                if (delta < -1e-6) {
                    reverse(tour.sequence.begin() + i, tour.sequence.begin() + k + 1);
                    tour.length += delta;
                    improvement = true;
                }
            }
        }
    }

    return tour;
}


//nodeswap
double Gain_From_Node_Swap(const vector<vector<double>>& distanceMatrix,
                           int X0_pred, int X0, int X0_succ,
                           int Y0_pred, int Y0, int Y0_succ) {
    double del_Length, add_Length;
    if (Y0 == X0_succ || X0_succ == Y0_pred) {
        del_Length = distanceMatrix[X0_pred][X0] + distanceMatrix[Y0][Y0_succ];
        add_Length = distanceMatrix[X0_pred][Y0] + distanceMatrix[X0][Y0_succ];
    } else if (X0 == Y0_succ || Y0_succ == X0_pred) {
        del_Length = distanceMatrix[Y0_pred][Y0] + distanceMatrix[X0][X0_succ];
        add_Length = distanceMatrix[Y0_pred][X0] + distanceMatrix[Y0][X0_succ];
    } else {
        del_Length = distanceMatrix[X0_pred][X0] + distanceMatrix[X0][X0_succ] +
                     distanceMatrix[Y0_pred][Y0] + distanceMatrix[Y0][Y0_succ];
        add_Length = distanceMatrix[X0_pred][Y0] + distanceMatrix[Y0][X0_succ] +
                     distanceMatrix[Y0_pred][X0] + distanceMatrix[X0][Y0_succ];
    }
    return del_Length - add_Length;
}

void Make_Node_Swap_Move(Tour& tour, int i, int j) {
    swap(tour.sequence[i], tour.sequence[j]);
}

Tour nodeSwap(const Tour& currentTour, const vector<vector<double>>& distanceMatrix) {
    Tour tour = currentTour; 
    bool locallyOptimal = false;

    while (!locallyOptimal) {
        locallyOptimal = true;
        int N = tour.sequence.size();

        for (int i = 0; i < N; ++i) {
            int X0_pred = tour.sequence[(N + i - 1) % N];
            int X0 = tour.sequence[i];
            int X0_succ = tour.sequence[(i + 1) % N];

            for (int j = i + 1; j < N; ++j) {
                int Y0_pred = tour.sequence[(N + j - 1) % N];
                int Y0 = tour.sequence[j];
                int Y0_succ = tour.sequence[(j + 1) % N];

                if (Gain_From_Node_Swap(distanceMatrix, X0_pred, X0, X0_succ, Y0_pred, Y0, Y0_succ) > 0) {
                    Make_Node_Swap_Move(tour, i, j);
                    locallyOptimal = false;
                    break; 
                }
            }
            if (!locallyOptimal) break; 
        }
    }

    
    tour.length = 0;
    for (int i = 0; i < tour.sequence.size() - 1; ++i) {
        tour.length += distanceMatrix[tour.sequence[i]][tour.sequence[i + 1]];
    }
   
    tour.length += distanceMatrix[tour.sequence.back()][tour.sequence.front()];
    return tour; 
}



Tour nodeShift(const Tour &currentTour, const vector<vector<double>>& distanceMatrix) {
    bool improvement = false;
    int n = currentTour.sequence.size();
    Tour bestTour = currentTour;
    double bestLength = calculateTourLength(bestTour.sequence, distanceMatrix);

    for (int i = 0; i < n; ++i) {
        int nodeToShift = bestTour.sequence[i];
        for (int j = 0; j < n; ++j) {
            if (i == j) continue; 

           
            vector<int> new_sequence = bestTour.sequence;
            new_sequence.erase(new_sequence.begin() + i);
            new_sequence.insert(new_sequence.begin() + j, nodeToShift);

            double newLength = calculateTourLength(new_sequence, distanceMatrix);
            if (newLength < bestLength) {
                bestTour.sequence = new_sequence;
                bestTour.length = newLength;
                improvement = true;
                bestLength = newLength;
                break;  
            }
        }
        if (improvement) break;  
    }

    return bestTour;
}