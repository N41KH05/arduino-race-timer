# Arduino sprint timer

A timing system for a running track, built on an Arduino. It uses starting lights, a start button and an IR sensor at the finish line. The program is written as a **state machine** without blocking delays: it uses `millis()` instead of `delay()`, so it keeps reading the button and the sensor while it times the race.

## How it works

| State | What happens |
|---|---|
| 1. Waiting | The blue LED blinks (200 ms on, 200 ms off). Pressing the start button starts a run. |
| 2. Starting lights | Red for 1 s, then yellow for 1 s, then green. |
| 3. Running | The timer starts when the light turns green. The elapsed time is printed to the serial monitor every 100 ms (`Aika: 3.40 s`, Finnish for "time"). |
| 4. Finished | When the runner breaks the finish-line IR beam, the final time is shown and kept until start is pressed again. |

If the finish sensor isn't triggered within 30 seconds, the run is cancelled and the system goes back to waiting.

The serial output is in Finnish.

## Wiring

| Pin | Connected to |
|---|---|
| D3 | Start button (input, active high) |
| D4 | Red LED |
| D5 | Yellow LED |
| D6 | Green LED |
| D7 | Blue LED |
| D8 | IR sensor at the finish line (input, active high) |

The serial monitor runs at 9600 baud.

## Building

Open `race_timer/race_timer.ino` in the Arduino IDE and upload it to an Arduino Uno or a compatible board.

Made for the embedded systems course at VAMK.
