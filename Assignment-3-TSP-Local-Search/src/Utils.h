#ifndef UTILS_H
#define UTILS_H

#include <vector>
#include <string>
using namespace std;

struct City {
    int id;
    double x;
    double y;
};

struct Tour {
    vector<int> sequence;
    double length;
};


vector<City> readTSPFile(const string& filename);
vector<vector<double>> computeDistanceMatrix(const vector<City>& cities);
double calculateDistance(const City& a, const City& b);
double calculateTourLength(const vector<int>& sequence, const vector<vector<double>>& distanceMatrix);

#endif
