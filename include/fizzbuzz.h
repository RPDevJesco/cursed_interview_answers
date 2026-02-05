//
// Created by jglov on 2/5/2026.
//

#ifndef CURSED_INTERVIEW_ANSWERS_FIZZBUZZ_H
#define CURSED_INTERVIEW_ANSWERS_FIZZBUZZ_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

/* ---------- divisibility helpers ---------- */

static inline bool fb_is_multiple_of_2_u64(uint64_t n) {
  /* bit trick: LSB 0 => even */
  return ((n >> 1) << 1) == n;
}

static inline bool fb_is_multiple_of_3_u64(uint64_t n) {
  return (n % 3u) == 0u;
}

static inline bool fb_is_multiple_of_5_u64(uint64_t n) {
  return (n % 5u) == 0u;
}

/* ---------- power helpers ---------- */

static inline bool fb_is_power_of_2_u64(uint64_t n) {
  /* power of 2 => exactly one bit set */
  return (n != 0u) && ((n & (n - 1u)) == 0u);
}

static inline bool fb_is_power_of_3_u64(uint64_t n) {
  if (n == 0u) return false;
  while ((n % 3u) == 0u) n /= 3u;
  return n == 1u;
}

static inline bool fb_is_power_of_5_u64(uint64_t n) {
  if (n == 0u) return false;
  while ((n % 5u) == 0u) n /= 5u;
  return n == 1u;
}

/* ---------- core formatting ---------- */

/* Writes the FizzBuzz(2,3,5) string for n into out (NUL-terminated).
   If n is not divisible by 2,3,5 it writes the number.
   Returns the number of chars written (excluding the NUL), like snprintf. */
static inline int fb_write_u64(uint64_t n, char* out, size_t cap) {
  if (!out || cap == 0) return 0;

  bool m2 = fb_is_multiple_of_2_u64(n);
  bool m3 = fb_is_multiple_of_3_u64(n);
  bool m5 = fb_is_multiple_of_5_u64(n);

  if (!m2 && !m3 && !m5) {
    return snprintf(out, cap, "%llu", (unsigned long long)n);
  }

  size_t pos = 0;

  if (m2) { /* "Fizz" */
    const char* s = "Fizz";
    for (size_t i = 0; s[i] && (pos + 1) < cap; ++i) out[pos++] = s[i];
  }
  if (m3) { /* "Buzz" */
    const char* s = "Buzz";
    for (size_t i = 0; s[i] && (pos + 1) < cap; ++i) out[pos++] = s[i];
  }
  if (m5) { /* "Bazz" */
    const char* s = "Bazz";
    for (size_t i = 0; s[i] && (pos + 1) < cap; ++i) out[pos++] = s[i];
  }

  out[pos] = '\0';
  return (int)pos;
}

/* Convenience: returns a pointer to a thread-local buffer containing the result.
   NOTE: subsequent calls overwrite the buffer (per thread). */
static inline const char* fb_to_cstr_u64(uint64_t n) {
#if defined(_MSC_VER)
  __declspec(thread) static char buf[64];
#else
  static _Thread_local char buf[64];
#endif
  fb_write_u64(n, buf, sizeof(buf));
  return buf;
}

/* Generates FizzBuzz lines for 1..limit and calls a callback with each line.
   Callback receives (n, text, user). */
typedef void (*fb_emit_fn)(uint64_t n, const char* text, void* user);

static inline void fb_generate_u64(uint64_t limit, fb_emit_fn emit, void* user) {
  if (!emit) return;
  for (uint64_t i = 1; i <= limit; ++i) {
    emit(i, fb_to_cstr_u64(i), user);
  }
}

#endif //CURSED_INTERVIEW_ANSWERS_FIZZBUZZ_H