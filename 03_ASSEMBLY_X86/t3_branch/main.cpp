// Задание 3. Тесты для функций из t3.asm и t3_var.asm
#include "check.hpp"
#include <cstdint>
#include <climits>

extern "C" {
    int64_t  my_abs(int64_t x);
    int64_t  max3(int64_t a, int64_t b, int64_t c);
    uint64_t gcd(uint64_t a, uint64_t b);
    int      checked_add(int64_t a, int64_t b, int64_t* out);
    uint64_t t3_var(uint64_t n);
}

// Эталонные реализации индивидуальной функции на C++
static uint64_t t3_ref(uint64_t n) {
    uint64_t r = 0;
    switch (VARIANT) {
    case 1: r = 1; for (uint64_t i = 2; i <= n; ++i) { if (r > UINT64_MAX / i) return 0; r *= i; } return r;
    case 2: r = 1; while (n >= 10) { n /= 10; ++r; } return r;
    case 3: while (n) { r += n % 10; n /= 10; } return r;
    case 4: while (n) { r += n & 1; n >>= 1; } return r;
    case 5: if (n < 2) return 0; for (uint64_t d = 2; d <= n / d; ++d) if (n % d == 0) return 0; return 1;
    case 6: { uint64_t a = 0, b = 1; while (n--) { uint64_t t = a + b; a = b; b = t; } return a; }
    case 7: while (n) { r = r * 10 + n % 10; n /= 10; } return r;
    case 8: while (n > 1) { n = (n & 1) ? 3 * n + 1 : n / 2; ++r; } return r;
    case 9: { uint64_t lo = 0, hi = n < 0xFFFFFFFFull ? n : 0xFFFFFFFFull;
              while (lo < hi) { uint64_t m = (lo + hi + 1) / 2; if (m * m <= n) lo = m; else hi = m - 1; } return lo; }
    case 10: if (!n) return 64; while (!(n & 1)) { ++r; n >>= 1; } return r;
    }
    return r;
}

int main() {
    std::printf("Variant %d\n", VARIANT);

    CHECK_EQ(my_abs(5), 5);
    CHECK_EQ(my_abs(-5), 5);
    CHECK_EQ(my_abs(0), 0);
    CHECK_EQ(my_abs(LLONG_MIN), LLONG_MIN);   // |MIN| не представимо!

    CHECK_EQ(max3(1, 2, 3), 3);
    CHECK_EQ(max3(3, 2, 1), 3);
    CHECK_EQ(max3(-1, -7, -3), -1);
    CHECK_EQ(max3(-5, 10, 2), 10);

    CHECK_EQ(gcd(48, 18), 6);
    CHECK_EQ(gcd(17, 5), 1);
    CHECK_EQ(gcd(0, 9), 9);
    CHECK_EQ(gcd(1000000007ULL * 3, 1000000007ULL * 5), 1000000007ULL);

    int64_t out = 777;
    CHECK_EQ(checked_add(2, 3, &out), 1);
    CHECK_EQ(out, 5);
    CHECK_EQ(checked_add(LLONG_MAX, 1, &out), 0);
    CHECK_EQ(out, 5);                          // не изменилось
    CHECK_EQ(checked_add(LLONG_MIN, -1, &out), 0);
    CHECK_EQ(checked_add(-100, 30, &out), 1);
    CHECK_EQ(out, -70);

    for (uint64_t n : {0ull, 1ull, 2ull, 3ull, 7ull, 10ull, 12ull, 20ull, 21ull,
                       27ull, 97ull, 100ull, 1230ull, 65536ull, 999983ull, 1000000ull})
        CHECK_EQ(t3_var(n), t3_ref(n));

    return check_summary();
}
