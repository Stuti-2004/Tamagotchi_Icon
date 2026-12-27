# OLED Tamagotchi

A little pixel-art creature that lives on a 0.96" I2C OLED, driven by an ESP32.

![The Tamagotchi character smiling](images/sprite1.png)

## Features

- Happy by default, with a gentle bob
- Neutral and crying animations, triggered over serial
- Returns to happy after 6 seconds
- Non-blocking animation using `millis()`
