// Задание 5. Тесты для функций из t5.asm и t5_var.asm
#include "check.hpp"
#include <cstring>
#include <cstdint>

extern "C" {
    uint64_t fact_rec(uint64_t n);
    int64_t  apply_sum(const int32_t* a, size_t n, int64_t (*f)(int32_t));
    uint32_t hash_v(const uint8_t* p, size_t n);
    int      check_integrity(const uint8_t* p, size_t n, uint32_t expected);

    // Вызывается из ассемблера при несовпадении хеша
    int g_tamper_calls = 0;
    void on_tamper(uint32_t got, uint32_t expected) {
        ++g_tamper_calls;
        std::printf("       on_tamper: got %08x, expected %08x\n", got, expected);
    }
}

// Функции, которые передаются в apply_sum
static int64_t sq(int32_t x)     { return (int64_t)x * x; }
static int64_t ident(int32_t x)  { return x; }
static int64_t one(int32_t)      { return 1; }

// Эталонная хеш-функция варианта на C++
static uint32_t hash_ref(const uint8_t* p, size_t n) {
    uint32_t h = 0;
    switch (VARIANT) {
    case 1: h = 5381; for (size_t i = 0; i < n; ++i) h = h * 33 + p[i]; break;
    case 2: for (size_t i = 0; i < n; ++i) h = p[i] + (h << 6) + (h << 16) - h; break;
    case 3: h = 2166136261u; for (size_t i = 0; i < n; ++i) { h ^= p[i]; h *= 16777619u; } break;
    case 4: h = 2166136261u; for (size_t i = 0; i < n; ++i) { h *= 16777619u; h ^= p[i]; } break;
    case 5: { uint32_t a = 1, b = 0;
              for (size_t i = 0; i < n; ++i) { a = (a + p[i]) % 65521; b = (b + a) % 65521; }
              h = (b << 16) | a; } break;
    case 6: for (size_t i = 0; i < n; ++i) { h += p[i]; h += h << 10; h ^= h >> 6; }
            h += h << 3; h ^= h >> 11; h += h << 15; break;
    case 7: for (size_t i = 0; i < n; ++i) { h = (h << 4) + p[i]; uint32_t g = h & 0xF0000000u;
                                              if (g) h ^= g >> 24; h &= ~g; } break;
    case 8: { uint8_t c = 0;
              for (size_t i = 0; i < n; ++i) { c ^= p[i];
                  for (int b = 0; b < 8; ++b) c = (c & 0x80) ? (uint8_t)((c << 1) ^ 0x07) : (uint8_t)(c << 1); }
              h = c; } break;
    case 9: { uint32_t s1 = 0, s2 = 0;
              for (size_t i = 0; i < n; ++i) { s1 = (s1 + p[i]) % 255; s2 = (s2 + s1) % 255; }
              h = (s2 << 8) | s1; } break;
    case 10: h = 0x12345678u; for (size_t i = 0; i < n; ++i) h = ((h << 5) | (h >> 27)) ^ p[i]; break;
    }
    return h;
}

int main() {
    std::printf("Variant %d\n", VARIANT);

    CHECK_EQ(fact_rec(0), 1);
    CHECK_EQ(fact_rec(1), 1);
    CHECK_EQ(fact_rec(5), 120);
    CHECK_EQ(fact_rec(20), 2432902008176640000ULL);

    const int32_t a[] = {1, -2, 3, -4, 100000};
    CHECK_EQ(apply_sum(a, 5, sq), 1 + 4 + 9 + 16 + 10000000000LL);
    CHECK_EQ(apply_sum(a, 5, ident), 99998);
    CHECK_EQ(apply_sum(a, 5, one), 5);
    CHECK_EQ(apply_sum(a, 0, one), 0);

    const char* texts[] = {"", "a", "abc", "Information security",
                           "The quick brown fox jumps over the lazy dog"};
    for (const char* t : texts) {
        auto p = (const uint8_t*)t;
        CHECK_EQ(hash_v(p, std::strlen(t)), hash_ref(p, std::strlen(t)));
    }
    static uint8_t big[100000];
    for (size_t i = 0; i < sizeof(big); ++i) big[i] = (uint8_t)(i * 7 + 13);
    CHECK_EQ(hash_v(big, sizeof(big)), hash_ref(big, sizeof(big)));

    // Контроль целостности: "подписываем" данные и портим один байт
    uint8_t doc[] = "Transfer 100 RUB to account 40817";
    const size_t n = sizeof(doc) - 1;
    const uint32_t etalon = hash_ref(doc, n);
    CHECK_EQ(check_integrity(doc, n, etalon), 1);
    CHECK_EQ(g_tamper_calls, 0);
    doc[9] = '9';                                // 100 -> 900
    CHECK_EQ(check_integrity(doc, n, etalon), 0);
    CHECK_EQ(g_tamper_calls, 1);

    return check_summary();
}
