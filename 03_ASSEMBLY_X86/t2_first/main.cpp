// Задание 2. Тесты для функций из t2.asm
#include "check.hpp"

extern "C" {
    int64_t  sum3(int64_t a, int64_t b, int64_t c);
    int64_t  mul10(int64_t x);
    uint64_t low32(uint64_t x);
    int64_t  sext32(int32_t x);
    int64_t  poly(int64_t x);
}

// Коэффициенты A, B, C многочлена по вариантам (индекс = номер варианта)
constexpr int64_t PA[] = {0,  3, 2,  5, -2,  4, 7, -3,  6, 9, -5};
constexpr int64_t PB[] = {0, -5, 7,  3,  9, -6, 2,  8, -1, 4, -7};
constexpr int64_t PC[] = {0,  7, -4, -9, 1, 11, -3, 5, -8, 2, 13};
static int64_t poly_ref(int64_t x) {
    return PA[VARIANT] * x * x + PB[VARIANT] * x + PC[VARIANT];
}

int main() {
    std::printf("Variant %d\n", VARIANT);

    CHECK_EQ(sum3(1, 2, 3), 6);
    CHECK_EQ(sum3(-10, 4, 5), -1);
    CHECK_EQ(sum3(4000000000LL, 4000000000LL, 1), 8000000001LL);

    CHECK_EQ(mul10(0), 0);
    CHECK_EQ(mul10(7), 70);
    CHECK_EQ(mul10(-123), -1230);

    CHECK_EQ(low32(0x1122334455667788ULL), 0x55667788ULL);
    CHECK_EQ(low32(0xFFFFFFFFFFFFFFFFULL), 0xFFFFFFFFULL);

    CHECK_EQ(sext32(-1), -1);
    CHECK_EQ(sext32(2147483647), 2147483647);

    for (int64_t x : {0, 1, -1, 2, 10, -7, 1000})
        CHECK_EQ(poly(x), poly_ref(x));

    return check_summary();
}
