// check.hpp - минимальный набор проверок для лабораторных по ассемблеру
#pragma once
#include <cstdio>
#include <cstdint>
#include <initializer_list>

inline int g_total = 0, g_failed = 0;

#define CHECK_EQ(expr, expected)                                              \
    do {                                                                      \
        ++g_total;                                                            \
        long long got_ = (long long)(expr);                                   \
        long long exp_ = (long long)(expected);                               \
        if (got_ == exp_) {                                                   \
            std::printf("[ OK ] %s = %lld\n", #expr, got_);                   \
        } else {                                                              \
            ++g_failed;                                                       \
            std::printf("[FAIL] %s = %lld, expected %lld   (line %d)\n",      \
                        #expr, got_, exp_, __LINE__);                         \
        }                                                                     \
    } while (0)

inline int check_summary() {
    std::printf("\n%d of %d checks passed%s\n", g_total - g_failed, g_total,
                g_failed ? "" : " - all OK");
    return g_failed ? 1 : 0;
}
