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
void addAppliance(Appliance a[], int *n) {
    if (*n >= MAX) {
        cout << "Appliance list is full.\n";
        return;
    }

    cout << "Enter appliance name: ";
    cin >> a[*n].name;

    cout << "Enter watts: ";
    cin >> a[*n].watts;

    cout << "Enter daily usage hours: ";
    cin >> a[*n].hours;

    cout << "Enter starting hour (0-23): ";
    cin >> a[*n].startHour;

    (*n)++;

    cout << "Appliance added successfully.\n";
}

void showAppliances(Appliance a[], int n) {
    if (n == 0) {
        cout << "No appliances available.\n";
        return;
    }

    for (int i = 0; i < n; i++) {
        cout << "\nName: " << a[i].name;
        cout << "\nWatts: " << a[i].watts;
        cout << "\nHours: " << a[i].hours;
        cout << "\nStart Hour: " << a[i].startHour << "\n";
    }
}
