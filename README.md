# Two-Player Reaction Time Game

A reaction game for the PIC16F877A microcontroller. A red light means wait. When the green light comes on, the first player to press their button wins, and the LCD shows the time in milliseconds.

## How it works

- **Millisecond timer:** Timer1 interrupts every 1 ms. At 4 MHz it counts 1000 instruction cycles, starting from 64536 (`0xFC18`), until it overflows.
- **Random wait:** the green light comes after about 2 to 6 seconds. The time taken to press Start seeds the random number, so it changes each round.
- **False starts:** pressing a button before the green light ends the round and shows which player did it.
- **Too slow:** the round ends if nobody presses within 5 seconds.
- **Best time:** shown on the start screen until the power goes off.

## Connections

| Part | Pins |
|---|---|
| 16x2 LCD | RC2 to RC7 |
| Green / red LED | RB0 / RB1 |
| Player 1 / player 2 button | RD0 / RD1 |
| Start button | RD7 |

## How to run

**Simulation:** open `Simulation/Reaction_Time_Game.pdsprj` in Proteus. If it asks for the program file, choose `Simulation/Project_Firmware.hex`.

**From source:** open `main.c` in mikroC PRO for PIC, select the PIC16F877A at 4 MHz, and build. The code uses mikroC's own LCD library and bit syntax, so other compilers need changes.

## Files

| File | Purpose |
|---|---|
| `main.c` | game loop, timer interrupt and LCD screens |
| `Simulation/` | Proteus project and compiled firmware |
