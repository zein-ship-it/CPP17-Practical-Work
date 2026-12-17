#pragma once

#ifdef MATHLIB_EXPORTS
#define MATHLIB_API __declspec(dllexport)
#else
#define MATHLIB_API __declspec(dllimport)
#endif

extern "C"
{
    MATHLIB_API double add(double a, double b);
    MATHLIB_API double subtract(double a, double b);
    MATHLIB_API double multiply(double a, double b);
    MATHLIB_API double divide(double a, double b);
    MATHLIB_API int get_remainder(int a, int b);
}