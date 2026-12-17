// Задание 4. Тесты для функций из t4.asm и t4_var.asm
#include "check.hpp"
#include <cstring>
#include <cstdint>

extern "C" {
    int64_t arr_sum(const int32_t* a, size_t n);
    size_t  my_strlen(const char* s);
    void    xor_buf(uint8_t* buf, size_t n, uint8_t key);
    void    to_hex(const uint8_t* src, size_t n, char* dst);
    // индивидуальные функции (объявлена только функция своего варианта)
#if VARIANT == 1
    size_t count_byte(const uint8_t* p, size_t n, uint8_t b);
#elif VARIANT == 2
    size_t argmax_i32(const int32_t* a, size_t n);
#elif VARIANT == 3
    void reverse_i32(int32_t* a, size_t n);
#elif VARIANT == 4
    void to_upper(char* s);
#elif VARIANT == 5
    size_t count_words(const char* s);
#elif VARIANT == 6
    int my_memcmp(const uint8_t* a, const uint8_t* b, size_t n);
#elif VARIANT == 7
    void caesar(char* s, uint8_t k);
#elif VARIANT == 8
    size_t count_digits_str(const char* s);
#elif VARIANT == 9
    size_t replace_byte(uint8_t* p, size_t n, uint8_t from, uint8_t to);
#elif VARIANT == 10
    int is_palindrome(const char* s);
#endif
}

#define CHECK_STR(expr, expected)                                             \
    do {                                                                      \
        ++g_total;                                                            \
        if (std::strcmp((expr), (expected)) == 0)                             \
            std::printf("[ OK ] %s = \"%s\"\n", #expr, (expr));               \
        else {                                                                \
            ++g_failed;                                                       \
            std::printf("[FAIL] %s = \"%s\", expected \"%s\" (line %d)\n",    \
                        #expr, (expr), (expected), __LINE__);                 \
        }                                                                     \
    } while (0)

int main() {
    std::printf("Variant %d\n", VARIANT);

    int32_t a[] = {1, -2, 3, 2000000000, 2000000000, -5};
    CHECK_EQ(arr_sum(a, 0), 0);
    CHECK_EQ(arr_sum(a, 3), 2);
    CHECK_EQ(arr_sum(a, 6), 3999999997LL);   // сумма не влезает в int32!

    CHECK_EQ(my_strlen(""), 0);
    CHECK_EQ(my_strlen("asm"), 3);
    CHECK_EQ(my_strlen("Information security"), 20);

    uint8_t msg[] = "Attack at dawn";
    const size_t len = sizeof(msg) - 1;
    xor_buf(msg, len, 0x5A);
    CHECK_EQ(msg[0], 'A' ^ 0x5A);
    CHECK_EQ(msg[len], 0);                    // за границу не вышли
    xor_buf(msg, len, 0x5A);                  // повторный XOR возвращает текст
    CHECK_STR((const char*)msg, "Attack at dawn");
    xor_buf(msg, 0, 0xFF);                    // n = 0 - ничего не делаем
    CHECK_STR((const char*)msg, "Attack at dawn");

    char hex[64];
    const uint8_t bytes[] = {0x00, 0x7F, 0xA5, 0xFF, 0x10};
    to_hex(bytes, 5, hex);
    CHECK_STR(hex, "007fa5ff10");
    to_hex(bytes, 0, hex);
    CHECK_STR(hex, "");

#if VARIANT == 1
    const uint8_t p[] = {1, 2, 3, 2, 2, 0xFF, 2};
    CHECK_EQ(count_byte(p, 7, 2), 4);
    CHECK_EQ(count_byte(p, 7, 0xFF), 1);
    CHECK_EQ(count_byte(p, 3, 2), 1);
    CHECK_EQ(count_byte(p, 0, 2), 0);
#elif VARIANT == 2
    int32_t b[] = {3, -1, 9, 4, 9, -20};
    CHECK_EQ(argmax_i32(b, 6), 2);
    CHECK_EQ(argmax_i32(b, 1), 0);
    int32_t c[] = {-7, -3, -5};
    CHECK_EQ(argmax_i32(c, 3), 1);
#elif VARIANT == 3
    int32_t b[] = {1, 2, 3, 4, 5};
    reverse_i32(b, 5);
    CHECK_EQ(b[0], 5); CHECK_EQ(b[2], 3); CHECK_EQ(b[4], 1);
    reverse_i32(b, 4);
    CHECK_EQ(b[0], 2); CHECK_EQ(b[3], 5); CHECK_EQ(b[4], 1);
    reverse_i32(b, 0);
    CHECK_EQ(b[0], 2);
#elif VARIANT == 4
    char s[] = "Hello, World! z{a`";
    to_upper(s);
    CHECK_STR(s, "HELLO, WORLD! Z{A`");
    char e[] = "";
    to_upper(e);
    CHECK_STR(e, "");
#elif VARIANT == 5
    CHECK_EQ(count_words(""), 0);
    CHECK_EQ(count_words("one"), 1);
    CHECK_EQ(count_words("  two   words  "), 2);
    CHECK_EQ(count_words("a b c d"), 4);
#elif VARIANT == 6
    const uint8_t x[] = {1, 2, 3, 200};
    const uint8_t y[] = {1, 2, 3, 100};
    const uint8_t z[] = {1, 2, 4, 0};
    CHECK_EQ(my_memcmp(x, x, 4), 0);
    CHECK_EQ(my_memcmp(x, y, 4), 1);          // 200 > 100 (без знака!)
    CHECK_EQ(my_memcmp(y, x, 4), -1);
    CHECK_EQ(my_memcmp(x, z, 4), -1);
    CHECK_EQ(my_memcmp(x, y, 3), 0);
    CHECK_EQ(my_memcmp(x, z, 0), 0);
#elif VARIANT == 7
    char s[] = "Hello, Zz!";
    caesar(s, 3);
    CHECK_STR(s, "Khoor, Cc!");
    caesar(s, 23);
    CHECK_STR(s, "Hello, Zz!");
    caesar(s, 0);
    CHECK_STR(s, "Hello, Zz!");
#elif VARIANT == 8
    CHECK_EQ(count_digits_str(""), 0);
    CHECK_EQ(count_digits_str("abc"), 0);
    CHECK_EQ(count_digits_str("pass2026word/:09"), 6);
#elif VARIANT == 9
    uint8_t p[] = {1, 0, 2, 0, 0, 3};
    CHECK_EQ(replace_byte(p, 6, 0, 0xEE), 3);
    CHECK_EQ(p[1], 0xEE); CHECK_EQ(p[5], 3);
    CHECK_EQ(replace_byte(p, 2, 0xEE, 7), 1);
    CHECK_EQ(p[3], 0xEE);
    CHECK_EQ(replace_byte(p, 0, 1, 9), 0);
#elif VARIANT == 10
    CHECK_EQ(is_palindrome(""), 1);
    CHECK_EQ(is_palindrome("a"), 1);
    CHECK_EQ(is_palindrome("abba"), 1);
    CHECK_EQ(is_palindrome("level"), 1);
    CHECK_EQ(is_palindrome("levels"), 0);
    CHECK_EQ(is_palindrome("ab"), 0);
#endif

    return check_summary();
}
