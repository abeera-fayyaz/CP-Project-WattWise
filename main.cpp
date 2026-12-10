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
int isPeak(int hour) {
    if (peakStart < peakEnd) {
        if (hour >= peakStart && hour < peakEnd)
            return 1;
    }
    else {
        if (hour >= peakStart || hour < peakEnd)
            return 1;
    }

    return 0;
}

void analyzeEnergy(Appliance a[], int n) {
    float totalEnergy = 0;
    float totalCost = 0;
    float peakEnergy = 0;
    float normalEnergy = 0;
    float highestLoad = 0;
    int highestHour = 0;

    float hourlyLoad[24] = {0};

    for (int i = 0; i < n; i++) {
        for (int h = 0; h < a[i].hours; h++) {
            int hour = (a[i].startHour + h) % 24;
            hourlyLoad[hour] += a[i].watts / 1000;
        }
    }

    for (int h = 0; h < 24; h++) {
        totalEnergy += hourlyLoad[h];

        if (isPeak(h)) {
            peakEnergy += hourlyLoad[h];
            totalCost += hourlyLoad[h] * peakRate;
        }
        else {
            normalEnergy += hourlyLoad[h];
            totalCost += hourlyLoad[h] * normalRate;
        }

        if (hourlyLoad[h] > highestLoad) {
            highestLoad = hourlyLoad[h];
            highestHour = h;
        }
    }

    cout << fixed << setprecision(2);

    cout << "\n===== ENERGY REPORT =====\n";
    cout << "Total Daily Energy: " << totalEnergy << " kWh\n";
    cout << "Peak Hour Energy: " << peakEnergy << " kWh\n";
    cout << "Normal Hour Energy: " << normalEnergy << " kWh\n";
    cout << "Daily Electricity Bill: Rs " << totalCost << "\n";
    cout << "Monthly Bill: Rs " << totalCost * 30 << "\n";
    cout << "Highest Load: " << highestLoad << " kW\n";
    cout << "Highest Load Hour: " << highestHour << ":00\n";

    cout << "\n===== HOURLY LOAD =====\n";

    for (int h = 0; h < 24; h++) {
        cout << h << ":00  " << hourlyLoad[h] << " kW";

        if (isPeak(h))
            cout << " (Peak)";

        cout << "\n";
    }

    ofstream file("history.txt", ios::app);

    if (file.is_open()) {
        file << totalEnergy << " " << totalCost << "\n";
        file.close();
        cout << "\nReport saved to history.txt\n";
    }
}
void saveData(Appliance a[], int n) {
    ofstream file("appliances.txt");

    if (!file) {
        cout << "File could not be opened.\n";
        return;
    }

    file << n << "\n";

    for (int i = 0; i < n; i++) {
        file << a[i].name << " "
             << a[i].watts << " "
             << a[i].hours << " "
             << a[i].startHour << "\n";
    }

    file.close();

    cout << "Data saved successfully.\n";
}

void loadData(Appliance a[], int *n) {
    ifstream file("appliances.txt");

    if (!file) {
        cout << "No saved file found.\n";
        return;
    }

    int count;
    file >> count;

    if (file.fail() || count < 0 || count > MAX) {
        cout << "Invalid file data.\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        file >> a[i].name
             >> a[i].watts
             >> a[i].hours
             >> a[i].startHour;

        if (file.fail()) {
            cout << "File data is incomplete.\n";
            return;
        }
    }

    *n = count;

    file.close();

    cout << "Data loaded successfully.\n";
}
void showHistory() {
    ifstream file("history.txt");

    if (!file) {
        cout << "No history available.\n";
        return;
    }

    float energy, cost;
    int count = 0;

    cout << "\n===== CONSUMPTION HISTORY =====\n";

    while (file >> energy >> cost) {
        count++;

        cout << "Record " << count;
        cout << " | Energy: " << energy;
        cout << " kWh | Cost: Rs " << cost << "\n";
    }

    if (count == 0)
        cout << "No records found.\n";

    file.close();
}
int main() {
    Appliance appliances[MAX];
    int n = 0;
    int choice;

    do {
        cout << "\n===== WATTWISE ENERGY PLANNER =====\n";
        cout << "1. Add Appliance\n";
        cout << "2. View Appliances\n";
        cout << "3. Analyze Energy Consumption\n";
        cout << "4. Save Appliances\n";
        cout << "5. Load Appliances\n";
        cout << "6. View History\n";
        cout << "7. Set Electricity Rates\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            addAppliance(appliances, &n);
            break;

        case 2:
            showAppliances(appliances, n);
            break;

        case 3:
            if (n > 0)
                analyzeEnergy(appliances, n);
            else
                cout << "Add appliances first.\n";
            break;

        case 4:
            saveData(appliances, n);
            break;

        case 5:
            loadData(appliances, &n);
            break;

        case 6:
            showHistory();
            break;

        case 7:
            cout << "Enter peak rate: ";
            cin >> peakRate;

            cout << "Enter normal rate: ";
            cin >> normalRate;

            cout << "Enter peak starting hour: ";
            cin >> peakStart;

            cout << "Enter peak ending hour: ";
            cin >> peakEnd;

            cout << "Rates updated.\n";
            break;

        case 0:
            cout << "Thank you for using WattWise.\n";
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}
