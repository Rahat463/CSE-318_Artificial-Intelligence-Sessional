
#include "car.h"
#include <sstream>
#include <vector>
#include <cassert>
using namespace std;

Car::Car(const string& data_line) {
    stringstream ss(data_line);
    string token;
    vector<string> tokens;

    while (getline(ss, token, ',')) {
        tokens.push_back(token);
    }

    assert(tokens.size() == 7 && "Each data line must have exactly 7 attributes.");

    buying = tokens[0];
    maint = tokens[1];
    doors = tokens[2];
    persons = tokens[3];
    lug_boot = tokens[4];
    safety = tokens[5];
    classification = tokens[6];
}
