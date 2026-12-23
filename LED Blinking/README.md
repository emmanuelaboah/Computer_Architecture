# Interrupt-driven LEDs

[led_blinking.c](led_blinking.c) maps the LEDs to RB1 and RB4. The Timer2 interrupt toggles both outputs and clears its interrupt flag. A change notification interrupt toggles the timer enable bit. The main loop calls the board's heartbeat routine.

An input change can occur on both edges of a switch. Verify switch configuration and debounce behavior on the target board before assuming one toggle per press.

[Original project report](LED_Blinking_PIC24.pdf) · [Wiring](images/hardware_design.png)

![Original LED controller flowchart](images/flowchart.png)
