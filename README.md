# arduino dino game

the chrome dino game but on a little oled screen with an arduino. press the button to jump over the cactuses, it gets faster the longer you go

![demo](images/demo.gif)

[video](images/demo.mp4)

<img src="images/gameplay.jpg" width="380"> <img src="images/setup.jpg" width="380">

## what you need

- arduino uno (nano should work too)
- 1.3" SH1106 oled 128x64 (i2c)
- a button
- breadboard + wires

## wiring

oled:
- VCC -> 5V
- GND -> GND
- SDA -> A4
- SCL -> A5

button:
- one leg -> pin 2
- other leg -> GND

no resistor needed for the button, it uses INPUT_PULLUP

## how to upload

1. install the **U8g2** library (Library Manager in Arduino IDE)
2. open `dino_game/dino_game.ino`
3. upload

if you have an SSD1306 screen instead change the first u8g2 line to:

```cpp
U8G2_SSD1306_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
```

## stuff you can change

- jump height: `vel = -5.0`
- gravity: `vel += 0.45`
- speed: goes up at 100, 250 and 500 points, change it at the bottom of `loop()`
- cactus sizes: `newCactus()`

high score resets when you unplug it
