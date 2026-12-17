#include <iostream>
#include <windows.h>
#include <limits>

using namespace std;

using StatsSumFunction = int(*)(const int[], int);
using StatsAverageFunction = double(*)(const int[], int);
using StatsCountFunction = int(*)(const int[], int);
using StatsVersionFunction = const char*(*)();

int main()
{
    HMODULE library = LoadLibraryA("Statistics.dll");

    if (library == nullptr)
    {
        cerr << "Error: Could not load Statistics.dll!" << endl;
        return 1;
    }

    auto stats_sum = reinterpret_cast<StatsSumFunction>(
        GetProcAddress(library, "stats_sum"));

    auto stats_average = reinterpret_cast<StatsAverageFunction>(
        GetProcAddress(library, "stats_average"));

    auto stats_count_positive = reinterpret_cast<StatsCountFunction>(
        GetProcAddress(library, "stats_count_positive"));

    auto stats_count_negative = reinterpret_cast<StatsCountFunction>(
        GetProcAddress(library, "stats_count_negative"));

    auto stats_version = reinterpret_cast<StatsVersionFunction>(
        GetProcAddress(library, "stats_version"));

    if (stats_sum == nullptr ||
        stats_average == nullptr ||
        stats_count_positive == nullptr ||
        stats_count_negative == nullptr ||
        stats_version == nullptr)
    {
        cerr << "Error: Required function not found!" << endl;
        FreeLibrary(library);
        return 1;
    }

    const int SIZE = 10;
    int data[SIZE];

    cout << "===== Statistics Calculator =====" << endl;
    cout << "Enter 10 integers:" << endl;

    for (int i = 0; i < SIZE; i++)
    {
        cout << "Element " << i + 1 << ": ";

        if (!(cin >> data[i]))
        {
            cerr << "Error: Invalid input!" << endl;
            FreeLibrary(library);
            return 1;
        }
    }
cout << "\nEntered array: ";

for (int i = 0; i < SIZE; i++)
{
    cout << data[i] << " ";
}

cout << endl;
    cout << "\n===== Statistics Results =====" << endl;

    cout << "Sum: "
         << stats_sum(data, SIZE) << endl;

    cout << "Average: "
         << stats_average(data, SIZE) << endl;

    cout << "Positive numbers: "
         << stats_count_positive(data, SIZE) << endl;

    cout << "Negative numbers: "
         << stats_count_negative(data, SIZE) << endl;

    cout << "Library version: "
         << stats_version() << endl;

    FreeLibrary(library);

    cout << "\nLibrary unloaded successfully." << endl;

    return 0;
}