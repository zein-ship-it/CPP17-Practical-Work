
#include <iostream>
#include "MathLib.h"

int main()
{
    int a, b;

    std::cout << "Enter first number: ";
    std::cin >> a;

    std::cout << "Enter second number: ";
    std::cin >> b;

    int result = add(a, b);

    std::cout << "Result: " << result << std::endl;

    return 0;
}
