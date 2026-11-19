#include "utilities.hpp"

#include <stdint.h>
#include <string.h>
#include <Arduino.h>

int const_memcmp(const void* a, const void* b, size_t n) {
    bool same = 0;
    for (size_t i = 0; i < n; i++) {
        delay(2);
        same |= ((const uint8_t*)a)[i] ^ ((const uint8_t*)b)[i];
    }
    return (same == 0) ? 0 : -1;
}

int not_safe_memcmp(const void* a, const void* b, size_t n) {
    for (size_t i = 0; i < n; i++) {
        delay(2);
        if (((const uint8_t*)a)[i] != ((const uint8_t*) b)[i]) {
            return -1;
        }
    }
    return 0;
}