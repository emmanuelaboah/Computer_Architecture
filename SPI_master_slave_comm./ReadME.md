# SPI between two PIC boards

The lab design uses two Microstick boards and an eight-LED binary display. The first board reads a command on port C. The second board uses that command to count up or down.

![Two PIC boards connected for the SPI exercise](spi.jpeg)

| Step | Command board | Display board |
| --- | --- | --- |
| Input | Detect a change on port C | Wait for the command |
| Transfer | Send one byte on SDO1 | Read the byte on SDI1 |
| Acknowledgment | Indicate receipt with an LED | Send the acknowledgment on SDO1 |
| Display | Wait for the next input | Update the eight LEDs in the selected direction |

This entry documents the wiring and intended exchange. The [LED controller](../LED%20Blinking/) and [intersection controller](../Traffic_light_intersection/) include C source.
