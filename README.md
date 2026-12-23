# Readme
This is a project building a universal CNC Jog to move around a CNC head.
Alternatively it can be used as a programmable keyboard.
The project is using a Raspberry Pi RP2040 which implements a USB HID keyboard device.
It features 12 Cherry MX compatible keys, a rotational encoder with navigation switches 
(up, down, left, right, center) plus an OLED 128x64 display.

I use it for my Carbide3D Shapeoko CNC, but it can work with any machine using keyboard shortcuts.

## Features
- open design with KiCad and open firmware implemented in C (CMake, VS Code)
- RP2040 implents a USB HID Keyoard plus USB CDC
- using Cherry MX compatible buttons with sockets, so you can use your preferred keys
- flexible number of keys: if you do not want/need a key, you do not need to have it, but can be filled with the enclosure
- behind each key and the rotary switch are addressable RBG LEDs, so you can add colors to the buttons
- button handling is configurable (what key(s) to send, etc)
- Additional OLED (128x64) to display status, e.g. current jogging axis and speed mode
- 3D printable enclosure

## Pictures
<a href="images/v0.1/v0.1-enclosure-buttons.jpg">
  <img src="images/v0.1/v0.1-enclosure-buttons.jpg" width="400">
</a>
<a href="images/v0.1/v0.1-pcb-top.jpg">
  <img src="images/v0.1/v0.1-pcb-top.jpg" width="400">
</a>

<a href="images/v0.1/v0.1-pcb-bottom.jpg">
  <img src="images/v0.1/v0.1-pcb-bottom.jpg" width="400">
</a>

<a href="images/v0.1/v0.1-enclosure-top.jpg">
  <img src="images/v0.1/v0.1-enclosure-top.jpg" width="400">
</a>

<a href="images/v0.1/v0.1-enclosure-some-keys.jpg">
  <img src="images/v0.1/v0.1-enclosure-some-keys.jpg" width="400">
</a>
<a href="images/v0.1/v0.1-jog-axis.jpg">
  <img src="images/v0.1/v0.1-jog-axis.jpg" width="400">
</a>

## PCB Versions
- v0.1: initial version. Rotary switch is rotated by 45 degrees.
- v0.2 (tbd)
  - fixed rotary switch footprint (rotated by 45 degrees)
  - smaller PCB

Happy controlling :-)
Erich
