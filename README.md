# Zephyr experiments

Small apps for the STM32F3DISCOVERY board.

- `circle_led`: moves a light around the board's LED ring.
- `reactiontest`: lights an LED after a random delay and prints how long you took to press the button.

## Build and flash

This repo sits at the top of a Zephyr workspace, next to `zephyr/` and `modules/`. From an app folder:

    west build -p always -b stm32f3_disco
    west flash

Built with Zephyr commit 475e36234317 and Zephyr SDK 1.0.1.
