# Custom LED Lighting Controller
This repository contains all relevant files for my custom LED lighting controller. It includes hardware designs,
schematics, and code. This project is solely developed by Brady Girard.

If anyone reads this, thank you for looking at my projects. I make them for niche personal uses, but they
let me learn new things and improve my electronics skills.

# Purpose
The purpose of this project was to upgrade a [lamp](original_lamp.JPG) I bought online. The lamp only came with white LEDs.
I preferred customizable LEDs, so I made this project. It uses an MCU to control the LEDs RGB values and
brightness. This project's operating principles can be applied to bigger lighting schemes but this project
is contained to one PCB.

# Implementation
The MCU used is an ATtiny85. It is powered by USB although it will not enumerate as a USB device. One of 
the two buttons controls brightness while the other controls the lighting effect. The buttons interact 
with the MCU through interrupts. The currently available lighting effects are:
- Fade: fades through all RGB values starting from 0xff0000 until it overflows back to 0xff0000.
- Colour Flash: flashes to a new colour on a fixed period. The colour is random.
- Pulse: picks a random colour and slowly increases brightness until max before decreasing to minimum.
- White: keeps all LEDs white and allows for brightness adjustment.

The LEDs chosen are the SK6812. They are RGB with no white light. To make the white light, all colour
channels are turned on simultaneously. They are interfaced through PWM, where a 24 bit integer is 
transmitted. The 24 bit integer consists of three 8 bit integers, where each 8 bits represent red, green,
and blue. The colours are transmitted following: green first, red second, and blue last. The Adafruit Neo
Pixel library was utilized for easy PWM transmission. There are four SK6812 LEDs where the output of one
is chained to the input of another. This allows for one data connection to control multiple LEDs. The 
buttons use software debouncing to limit false activations. For a bill of materials, see the
[hardware folder]().
