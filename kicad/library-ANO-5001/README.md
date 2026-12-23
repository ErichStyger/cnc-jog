# Adafruit 5001 ANO encoder for KiCad

The library contains the symbol and matching footprint for the bare Adafruit 5001
encoder. The footprint origin is the center of the wheel.

In KiCad, add `Adafruit_ANO_5001.kicad_sym` via **Preferences → Manage Symbol
Libraries** and `Adafruit_ANO_5001.pretty` via **Preferences → Manage Footprint
Libraries**. Use the footprint library nickname `Adafruit_ANO_5001` so the symbol's
default assignment resolves. Add the `Adafruit_ANO_5001` symbol to your schematic.

Connect COM_A and COM_B to ground for active-low inputs. COM_A serves
A, B and S1 (center). COM_B serves S2 (down), S3 (right), S4 (up) and
S5 (left). Use GPIO pull-ups on the seven signal lines.

## Sources and credit

The land pattern is adapted from the ENCODER_ANO package in the
[Adafruit 5221 Eagle breakout design](https://github.com/adafruit/Adafruit-ANO-Rotary-Navigation-Encoder-Breakout-PCB),
designed by Limor Fried/Ladyada for Adafruit Industries and released
under CC BY-SA 3.0. This adaptation preserves the nine plated pads and
six unplated holes, changes the drawing layers and silkscreen, and adds
a courtyard and a new KiCad symbol. See LICENSE.txt for CC BY-SA 3.0.
The matching pin groups and names follow
[Adafruit's pinout guide](https://learn.adafruit.com/ano-rotary-encoder/pinouts).
