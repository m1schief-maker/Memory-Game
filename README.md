# Memory-Game
The popular memory game, designed using ESP32. 

The game explained:
When powered, ESP32 lights up the OLED and the array of buttons and LEDs becomes active. Each button controls one LED.
When all four buttons are pressed together, the memory game begins!

The game is divided into levels, you porgress if you mantain a winning streak. As soon as you lose a level, you fall back to level 1.
For level 'n', the four LEDs glow one at a time, in an arbitrary permutation of length 'n'. The task is to replicate the pattern of the LEDs via the buttons. If you do it successfully, you proceed to the next level.

As of now, the game has these (limited) features only. I plan on making the hardware user-friendly, and adding more game-like features to my game.
