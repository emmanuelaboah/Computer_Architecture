# PIC24 timing and interrupts

Two C projects for the PIC24FJ64GB002 explore how a microcontroller decides when to change its outputs. The intersection controller polls Timer1. The LED controller handles Timer2 and switch events with interrupts.

## One sequence, two schedules

The intersection controller cycles through eight output patterns. After 20 cycles, the order stays the same and the timing changes. States 2 and 4 show the largest change, from **3,000 to 55,000 timer counts** each.

![One cycle on a shared scale. The first schedule totals 206,000 timer counts and the second totals 420,000. Each numbered state is followed by a yellow phase.](Traffic_light_intersection/images/timing.png)

The [schedule](Traffic_light_intersection/schedule.h) chooses the next output mask and duration. The [firmware](Traffic_light_intersection/traffic_light.c) writes that mask to `LATB`, resets Timer1 and polls until it reaches the threshold. Separating these steps lets the same schedule run in a desktop test.

## Verify the schedule

Run `make test` with Make and a C99 compiler. The [host test](tests/test_schedule.c) checks all 480 output masks and thresholds, the change at cycle 21 and the return to the first phase after cycle 60.

## Lab materials

| Project | What to inspect |
| --- | --- |
| [Intersection controller](Traffic_light_intersection/) | Timing table, polling loop and state transitions |
| [Interrupt-driven LEDs](LED%20Blinking/) | Interrupt handlers, wiring, flowchart and original lab report |
| [SPI communication](SPI_master_slave_comm./) | Two-board command and acknowledgment design with a wiring photograph |

The board projects use Microchip MPLAB and PIC24 device headers. The LED example also uses board support macros and a heartbeat routine. The diagram shows programmed timer counts. Measuring elapsed time requires the target board.
