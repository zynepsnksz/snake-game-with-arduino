# Arduino Snake Game 🐍

This is a classic Snake Game built for the Arduino Uno (R3) using an 8x8 NeoPixel Matrix, two push buttons for controls, and a passive buzzer for sound effects.

## Hardware Required
- Arduino Uno R3 (or compatible)
- 8x8 WS2812B NeoPixel RGB LED Matrix
- 2x Push Buttons
- 1x Passive Buzzer
- Jumper wires and breadboard

## Pin Configuration
- **NeoPixel Matrix:** Digital Pin 6
- **Left Button:** Digital Pin 2 (Uses Internal Pull-up)
- **Right Button:** Digital Pin 3 (Uses Internal Pull-up)
- **Passive Buzzer:** Digital Pin 4

## Features
- **Library Structure:** The game logic is cleanly separated into `SnakeGame.h` and `SnakeGame.cpp` for modularity.
- **Sound Effects:**
  - Start Game Melody
  - Eating Apple Beep
  - Game Over Tone
- **Visuals:** Fireworks animation, scrolling text ("HITIT UNIVERSITESI"), and score display upon Game Over.

## How to Play
1. The game starts with a scrolling text and fireworks animation.
2. Press any button to start the game.
3. Use the **Left** and **Right** buttons to control the snake's direction relative to its current path.
4. Eat the red apples to grow your snake and increase your score. As you eat, the game speeds up!
5. Don't hit the walls or yourself!

## Libraries Used
- [Adafruit NeoPixel](https://github.com/adafruit/Adafruit_NeoPixel)

## License
MIT
