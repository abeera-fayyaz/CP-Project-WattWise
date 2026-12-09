#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

const int MAX = 20;

struct Appliance {
    char name[30];
    float watts;
    int hours;
    int startHour;
};

float peakRate = 40;
float normalRate = 30;
int peakStart = 18;
int peakEnd = 22;
