// main.c
#include <stdio.h>
#include <stdint.h>

#include "include/is_even.h"
#include "include/palindromes.h"
#include "include/fizzbuzz.h"

/* -------- FizzBuzz emitter -------- */
static void print_fb(uint64_t n, const char* text, void* user) {
    (void)user;
    /* Standard-style: print just the token or the number */
    (void)n;
    puts(text);
}

int main(void) {
    puts("=== is_even demo ===");
    {
        int samples[] = { -3, -2, -1, 0, 1, 2, 3, 42, 99 };
        size_t count = sizeof(samples) / sizeof(samples[0]);

        for (size_t i = 0; i < count; ++i) {
            int n = samples[i];

            /* If your is_even.h exposes a different function name, change it here. */
            int even = is_even_int(n);

            printf("%d -> %s\n", n, even ? "even" : "odd");
        }
    }

    puts("\n=== palindrome demo (strings) ===");
    {
        const char* words[] = {
            "",
            "racecar",
            "level",
            "abba",
            "abc",
            "Aba" /* case-sensitive by default */
          };
        size_t count = sizeof(words) / sizeof(words[0]);

        for (size_t i = 0; i < count; ++i) {
            const char* s = words[i];
            printf("\"%s\" -> %s\n", s, pal_is_palindrome_cstr(s) ? "palindrome" : "not");
        }
    }

    puts("\n=== palindrome demo (integers) ===");
    {
        uint64_t nums[] = { 0, 1, 11, 121, 12321, 123, 10, 1001, 4004, 123456 };
        size_t count = sizeof(nums) / sizeof(nums[0]);

        for (size_t i = 0; i < count; ++i) {
            uint64_t n = nums[i];
            printf("%llu (decimal) -> %s\n",
                   (unsigned long long)n,
                   pal_is_palindrome_u64_decimal(n) ? "palindrome" : "not");
        }

        puts("\nBinary palindrome over significant width:");
        for (size_t i = 0; i < count; ++i) {
            uint64_t n = nums[i];
            printf("%llu (binary) -> %s\n",
                   (unsigned long long)n,
                   pal_is_palindrome_u64_binary(n) ? "palindrome" : "not");
        }
    }

    puts("\n=== fizzbuzz demo (2,3,5) for 1..30 ===");
    fb_generate_u64(30, print_fb, NULL);

    return 0;
}
