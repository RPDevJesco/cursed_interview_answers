//
// Created by jglov on 2/5/2026.
//

#ifndef CURSED_INTERVIEW_ANSWERS_IS_EVEN_H
#define CURSED_INTERVIEW_ANSWERS_IS_EVEN_H

#include <stdbool.h>

static inline bool is_even_int(int n) {
    return ((n >> 1) << 1) == n;
}

static inline bool is_even_u(unsigned int n) {
    return ((n >> 1) << 1) == n;
}

#endif //CURSED_INTERVIEW_ANSWERS_IS_EVEN_H