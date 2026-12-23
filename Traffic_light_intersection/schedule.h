#ifndef INTERSECTION_SCHEDULE_H
#define INTERSECTION_SCHEDULE_H

#include <stdint.h>

enum { PHASE_COUNT = 8, FIRST_CYCLES = 20, TOTAL_CYCLES = 60 };

typedef struct {
    uint16_t mask;
    uint16_t ticks;
} Phase;

typedef struct {
    uint8_t cycle;
    uint8_t phase;
} Schedule;

/* Start with a zero-initialized cursor. Each call consumes one output phase. */
static inline Phase next_phase(Schedule *cursor) {
    static const struct {
        uint16_t mask;
        uint16_t first_ticks;
        uint16_t second_ticks;
    } plan[PHASE_COUNT] = {
        /* LATB   cycles 1–20   cycles 21–60 */
        {0x208C,      50000,          65000},  /* State 1 */
        {0x2092,      25000,          45000},  /* Yellow 1 */
        {0x20A1,       3000,          55000},  /* State 2 */
        {0x2111,      25000,          45000},  /* Yellow 2 */
        {0x2209,      50000,          65000},  /* State 3 */
        {0x4109,      25000,          45000},  /* Yellow 3 */
        {0x8089,       3000,          55000},  /* State 4 */
        {0x408A,      25000,          45000},  /* Yellow 4 */
    };

    const uint8_t i = cursor->phase;
    Phase output = {
        plan[i].mask,
        cursor->cycle < FIRST_CYCLES ? plan[i].first_ticks : plan[i].second_ticks
    };
    if (++cursor->phase == PHASE_COUNT) {
        cursor->phase = 0;
        if (++cursor->cycle == TOTAL_CYCLES) {
            cursor->cycle = 0;
        }
    }
    return output;
}

#endif
