# CP-Project-WattWise

# WattWise — Smart Household Energy Load & Peak-Hour Calculator

A C++ console application that tracks household appliances, calculates hourly power loads (kW) across a 24-hour cycle, separates peak and off-peak electricity consumption, estimates daily and monthly bills, and saves appliance records and consumption history to text files.

## Team Members
| Name | Enrollment / Registration No. | GitHub Username |
| Abeera Fayaz | 09-131262-111 | [@abeera-fayyaz](https://github.com/abeera-fayyaz) |
| Mahnoor Ishtiaq | 09-131262-039 | [@noorishtiaq09-png](https://github.com/noorishtiaq09-png) |

## Features
- **Appliance Management:** Add and view household appliances with wattage, daily usage hours, and starting hour (0–23).
- **24-Hour Load & Tariff Analysis:** Computes hourly load profiles, identifies peak-load hours, and calculates daily and 30-day projected electricity bills using configurable peak and normal tariff rates.
- **Persistent Storage (File Handling):** Saves and loads appliance lists via `appliances.txt` and logs energy report summaries to `history.txt`.

## C++ Concepts Used
- **Structures (`struct Appliance`):** Stores appliance name, power rating in watts, daily hours, and start hour.
- **Arrays:** Fixed-size `Appliance` array (`MAX = 20`) and a 24-element `hourlyLoad` array.
- **Pointers:** Passes appliance count by pointer (`int *n`) to `addAppliance()` and `loadData()`.
- **Functions, Loops & Conditionals:** Modular menu-driven architecture using `do-while`, `switch-case`, nested `for` loops, and `if-else` tariff checks.
- **File Handling (`fstream`):** Reads and writes persistent data using `ifstream` and `ofstream`.

## How to Compile and Run

### Using an IDE (Dev-C++, or VS Code)
1. Download or clone this repository and open `main.cpp` in your C++ IDE.
2. Click **Compile & Run** (or press `F11` in Dev-C++)
3. Use the numbered menu in the console to add appliances, analyze energy consumption, or save/load data.
