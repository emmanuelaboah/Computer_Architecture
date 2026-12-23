#include <assert.h>
#include <stdio.h>

#include "../Traffic_light_intersection/schedule.h"

#ifdef NDEBUG
#error "Schedule checks require assertions"
#endif

int main(void) {
    /* Expected values from the original two blocks of register writes. */
    const uint16_t masks[] = {
        0x208C, 0x2092, 0x20A1, 0x2111, 0x2209, 0x4109, 0x8089, 0x408A
    };
    const uint16_t first[] = {50000, 25000, 3000, 25000};
    const uint16_t second[] = {65000, 45000, 55000, 45000};
    Schedule cursor = {0};
    unsigned long total = 0;

    for (unsigned cycle = 0; cycle < 60; ++cycle) {
        unsigned long ticks = 0;
        const uint16_t *expected = cycle < 20 ? first : second;
        for (unsigned i = 0; i < 8; ++i) {
            const Phase output = next_phase(&cursor);
            assert(output.mask == masks[i]);
            assert(output.ticks == expected[i % 4]);
            ticks += output.ticks;
        }
        assert(ticks == (cycle < 20 ? 206000UL : 420000UL));
        total += ticks;
    }
    assert(total == 20920000UL);
    assert(cursor.cycle == 0 && cursor.phase == 0);
    const Phase restart = next_phase(&cursor);
    assert(restart.mask == masks[0] && restart.ticks == first[0]);
    printf("Verified 480 phases, %lu timer counts and rollover.\n", total);
    return 0;
}
