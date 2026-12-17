#include <iostream>
#include <windows.h>
#include <limits>

using namespace std;

using RectangleAreaFunction = double(*)(double, double);
using CircleAreaFunction = double(*)(double);

int main()
{
    HMODULE library = LoadLibraryA("Geometry.dll");

    if (library == nullptr)
    {
        cerr << "Error: Could not load Geometry.dll!" << endl;
        return 1;
    }

    FARPROC rectangle_address =
        GetProcAddress(library, "rectangle_area");

    FARPROC circle_address =
        GetProcAddress(library, "circle_area");

    if (rectangle_address == nullptr || circle_address == nullptr)
    {
        cerr << "Error: Required function not found!" << endl;
        FreeLibrary(library);
        return 1;
    }

    auto rectangle_area =
        reinterpret_cast<RectangleAreaFunction>(rectangle_address);

    auto circle_area =
        reinterpret_cast<CircleAreaFunction>(circle_address);

    int choice;

    do
    {
        cout << "\n===== Geometry Calculator =====" << endl;
        cout << "1. Rectangle area" << endl;
        cout << "2. Circle area" << endl;
        cout << "0. Exit" << endl;
        cout << "Choose an option: ";

        if (!(cin >> choice))
        {
            cout << "Error: Invalid input!" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 1)
        {
            double width, height;

            cout << "Enter width: ";
            if (!(cin >> width))
            {
                cout << "Error: Invalid number!" << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            cout << "Enter height: ";
            if (!(cin >> height))
            {
                cout << "Error: Invalid number!" << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            if (width <= 0 || height <= 0)
            {
                cout << "Error: Dimensions must be positive!" << endl;
                continue;
            }

            cout << "Rectangle area: "
                 << rectangle_area(width, height) << endl;
        }
        else if (choice == 2)
        {
            double radius;

            cout << "Enter radius: ";
            if (!(cin >> radius))
            {
                cout << "Error: Invalid number!" << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            if (radius <= 0)
            {
                cout << "Error: Radius must be positive!" << endl;
                continue;
            }

            cout << "Circle area: "
                 << circle_area(radius) << endl;
        }
        else if (choice != 0)
        {
            cout << "Error: Invalid menu option!" << endl;
        }

    } while (choice != 0);

    FreeLibrary(library);

    cout << "Library unloaded successfully." << endl;

    return 0;
}