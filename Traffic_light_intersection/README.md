# Intersection controller

Each call to [`next_phase`](schedule.h) returns the next 16-bit output mask and Timer1 threshold. A zero-initialized `Schedule` starts at state 1. Each numbered state leads to its corresponding yellow phase. Yellow 4 advances the cycle counter and returns to state 1.

![The two eight-phase schedules drawn on a common timer-count scale](images/timing.png)

| Cycles | States 1 and 3, each | States 2 and 4, each | Each yellow | Total per cycle |
| --- | ---: | ---: | ---: | ---: |
| 1–20 | 50,000 | 3,000 | 25,000 | 206,000 |
| 21–60 | 65,000 | 55,000 | 45,000 | 420,000 |

The full schedule runs for 20 × 206,000 + 40 × 420,000 = **20,920,000 programmed counts** before repeating. Run `make test` from the repository root to [check the sequence](../tests/test_schedule.c).

## Board interface

The [PIC24 lab firmware](traffic_light.c) writes one pattern to `LATB` and resets `TMR1` for each phase. The main loop remains busy until the counter reaches the threshold. The [LED controller](../LED%20Blinking/) shows how interrupt handlers allow other work in the main loop.
