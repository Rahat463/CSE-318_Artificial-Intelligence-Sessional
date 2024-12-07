
#ifndef CAR_H
#define CAR_H

#include <string>
#include <map>
using namespace std;

class Car {
public:
    string buying;
    string maint;
    string doors;
    string persons;
    string lug_boot;
    string safety;
    string classification;

    Car(const string& data_line);
};

#endif
