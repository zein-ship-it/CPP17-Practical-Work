
#include <iostream>
#include "ArrayLib.h"

using namespace std;

void test_array(const int arr[], int size, int test_number)
{
    cout << "\n===== Test " << test_number << " =====\n";

    cout << "Array: ";

    for (int i = 0; i < size; i++)
        cout << arr[i] << " ";

    cout << "\n";

    cout << "Sum: " << array_sum(arr, size) << endl;
    cout << "Minimum: " << array_min(arr, size) << endl;
    cout << "Maximum: " << array_max(arr, size) << endl;
    cout << "Average: " << array_average(arr, size) << endl;
    cout << "Elements greater than 5: "
         << count_greater(arr, size, 5) << endl;
}

int main()
{
    int arr1[] = {4, -2, 7, 10, 1};
    int arr2[] = {5};
    int arr3[] = {-4, -8, -1};
    int arr4[] = {0, 0, 0};

    test_array(arr1, 5, 1);
    test_array(arr2, 1, 2);
    test_array(arr3, 3, 3);
    test_array(arr4, 3, 4);

    cout << "\n===== Empty array test =====\n";
    cout << "Sum: " << array_sum(nullptr, 0) << endl;
    cout << "Average: " << array_average(nullptr, 0) << endl;

    return 0;
}
