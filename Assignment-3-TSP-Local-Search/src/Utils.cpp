#include "Utils.h"
#include <fstream>
#include <cmath>
#include <sstream>
using namespace std;

vector<City> readTSPFile(const string& filename) {
    vector<City> cities;
    ifstream infile(filename);
    string line;

    // Skip header lines
    while (getline(infile, line)) {
        if (line == "NODE_COORD_SECTION") {
            break;
        }
    }

    // Read city coordinates
    while (getline(infile, line)) {
        if (line == "EOF") {
            break;
        }
        istringstream iss(line);
        int id;
        double x, y;
        if (!(iss >> id >> x >> y)) {
            continue;
        }
        cities.push_back({id, x, y});
    }

    return cities;
}

vector<vector<double>> computeDistanceMatrix(const vector<City>& cities) {
    int n = cities.size();
    vector<vector<double>> distanceMatrix(n, vector<double>(n, 0.0));

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            distanceMatrix[i][j] = calculateDistance(cities[i], cities[j]);
        }
    }

    return distanceMatrix;
}

double calculateDistance(const City& a, const City& b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

double calculateTourLength(const vector<int>& sequence, const vector<vector<double>>& distanceMatrix) {
    double length = 0.0;
    for (size_t i = 0; i < sequence.size() - 1; ++i) {
        length += distanceMatrix[sequence[i]][sequence[i + 1]];
    }
    return length;
}
