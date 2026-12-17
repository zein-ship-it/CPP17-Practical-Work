#include "ArrayLib.h"

int array_sum(const int arr[], int size)
{
    if (arr == nullptr || size <= 0)
        return 0;

    int sum = 0;

    for (int i = 0; i < size; i++)
        sum += arr[i];

    return sum;
}

int array_min(const int arr[], int size)
{
    if (arr == nullptr || size <= 0)
        return 0;

    int min_value = arr[0];

    for (int i = 1; i < size; i++)
        if (arr[i] < min_value)
            min_value = arr[i];

    return min_value;
}

int array_max(const int arr[], int size)
{
    if (arr == nullptr || size <= 0)
        return 0;

    int max_value = arr[0];

    for (int i = 1; i < size; i++)
        if (arr[i] > max_value)
            max_value = arr[i];

    return max_value;
}

double array_average(const int arr[], int size)
{
    if (arr == nullptr || size <= 0)
        return 0.0;

    return static_cast<double>(array_sum(arr, size)) / size;
}

int count_greater(const int arr[], int size, int value)
{
    if (arr == nullptr || size <= 0)
        return 0;

    int count = 0;

    for (int i = 0; i < size; i++)
        if (arr[i] > value)
            count++;

    return count;
}