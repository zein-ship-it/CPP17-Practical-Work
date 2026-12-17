
#include <iostream>
#include "MathLib.h"

using namespace std;

int main()
{
    int choice;
    double a, b;

    do
    {
        cout << "\nChoose operation:\n";
        cout << "1. Addition\n";
        cout << "2. Subtraction\n";
        cout << "3. Multiplication\n";
        cout << "4. Division\n";
        cout << "5. Remainder\n";
        cout << "0. Exit\n";
        cout << "Your choice: ";

        if (!(cin >> choice))
        {
            cout << "Error: Invalid input!\n";
            return 1;
        }

        if (choice == 0)
        {
            cout << "Program finished.\n";
            break;
        }

        if (choice < 1 || choice > 5)
        {
            cout << "Invalid choice!\n";
            continue;
        }

        cout << "Enter first number: ";
        if (!(cin >> a))
        {
            cout << "Error: Invalid number!\n";
            return 1;
        }

        cout << "Enter second number: ";
        if (!(cin >> b))
        {
            cout << "Error: Invalid number!\n";
            return 1;
        }

        switch (choice)
        {
            case 1:
                cout << "Result: " << add(a, b) << endl;
                break;

            case 2:
                cout << "Result: " << subtract(a, b) << endl;
                break;

            case 3:
                cout << "Result: " << multiply(a, b) << endl;
                break;

            case 4:
                if (b == 0)
                    cout << "Error: Division by zero!\n";
                else
                    cout << "Result: " << divide(a, b) << endl;
                break;

            case 5:
                if (b == 0)
                    cout << "Error: Division by zero!\n";
                else
                    cout << "Result: " << get_remainder(
                        static_cast<int>(a),
                        static_cast<int>(b)
                    ) << endl;
                break;
        }

    } while (true);

    return 0;
}
