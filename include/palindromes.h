//
// Created by jglov on 2/5/2026.
//

#ifndef CURSED_INTERVIEW_ANSWERS_PALINDROMES_H
#define CURSED_INTERVIEW_ANSWERS_PALINDROMES_H

/* ---------- internal helpers (C/C++) ---------- */

/* multiply by 10 using shifts: x*10 = (x<<3) + (x<<1) */
static inline uint64_t pal_mul10_u64(uint64_t x) {
    return (x << 3) + (x << 1);
}

/* ---------- C API ---------- */

/* String palindrome: compares bytes exactly (no case-folding, no skipping spaces). */
static inline bool pal_is_palindrome_cstr(const char* s) {
    if (!s) return false;

    const char* end = s;
    while (*end) ++end;          /* find NUL */
    if (end == s) return true;   /* empty string */

    --end; /* last char */
    while (s < end) {
        if ((unsigned char)*s != (unsigned char)*end) return false;
        ++s;
        --end;
    }
    return true;
}

/* Decimal palindrome for unsigned integers (base-10 digit palindrome).
   Uses bitshifts for multiplying by 10 when building the reverse. */
static inline bool pal_is_palindrome_u64_decimal(uint64_t n) {
    /* reverse digits and compare */
    uint64_t x = n;
    uint64_t rev = 0;

    while (x != 0) {
        uint64_t digit = x % 10u;
        rev = pal_mul10_u64(rev) + digit; /* rev = rev*10 + digit */
        x /= 10u;
    }

    return rev == n;
}

/* Signed overload: by default treats negatives as NOT palindromes. */
static inline bool pal_is_palindrome_i64_decimal(int64_t n) {
    if (n < 0) return false;
    return pal_is_palindrome_u64_decimal((uint64_t)n);
}

/* Binary palindrome: checks if the bit pattern is palindromic over its significant width.
   (Uses bitshifts only for the core logic.) */
static inline bool pal_is_palindrome_u64_binary(uint64_t n) {
    if (n == 0) return true;

    /* find index of highest set bit */
    unsigned hi = 63;
    while (((n >> hi) & 1ull) == 0ull) {
        if (hi == 0) break;
        --hi;
    }

    unsigned lo = 0;
    while (lo < hi) {
        uint64_t a = (n >> lo) & 1ull;
        uint64_t b = (n >> hi) & 1ull;
        if (a != b) return false;
        ++lo;
        --hi;
    }
    return true;
}

#endif //CURSED_INTERVIEW_ANSWERS_PALINDROMES_H