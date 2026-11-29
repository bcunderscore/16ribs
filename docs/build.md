# Build

Solder the [PCB](#pcb) first, then put it in the [case](#case).

## PCB

### 1. Diodes

Diodes go on the front with the stripe toward the square pad.

![Through hole diodes with the stripe toward the square pad](../images/diodes.jpg)

### 2. Power switch, reset button and battery connector

Skip this if JLC placed them. A wired build doesn't use the switch or the
connector, but the case needs the switch.

### 3. Battery (wireless only)

Never plug a battery into a wired build. The Pro Micro puts 5V on the
battery connector and will damage the battery.

Check the plug with a meter first. JST polarity isn't standard and a
reversed battery kills the nice!nano. Plus is the pin closest to the
controller.

Switch the power off, plug in the battery and lay it where the nice!nano
goes. The switch has to be on to charge over USB.

![The battery plug next to J2 before it goes in](../images/battery.jpg)

### 4. Controller

Both controllers go chip side up, with the USB port at the board edge.

#### Wired

The Pro Micro RP2040 fills every hole in the footprint.

![Pro Micro RP2040 filling every hole, display header beside it](../images/controller-wired.jpg)

#### Wireless

The nice!nano is one pin shorter than the footprint. Seat it one row down
and leave the two top corner holes empty, along with its small B+ and B-
holes.

Solder the headers to the nice!nano first. Set it on the board over the
battery and tack one pin on each side, so the battery sets the height. Be
careful with the iron near the battery. Slide the battery out, solder the
rest, cut the pin tails flush and slide it back in.

On hotswap headers like the
[EZ-Solder Machine Sockets and Headers](https://typeractive.xyz/products/ez-machine-sockets-and-headers),
solder the sockets flush to the board instead. They leave enough room on
their own, and you can pull the nice!nano to fit the battery any time.

![nice!nano seated one row down with a gap underneath for the battery](../images/controller-wireless.jpg)

### 5. nice!view

Optional, recommended for the custom UI. Solder the 1x5 female
header and plug the nice!view in.

### 6. Sockets

Sockets go on the back. Skip this if JLC placed them. You can also skip
them and solder the switches straight to the board if you prefer.

### 7. Flash and test

#### Wired

The first time, hold BOOT on the Pro Micro while you plug it in. After
that, double tap reset. Drag `16ribs-wired.uf2` onto the `RPI-RP2` drive.
If macOS refuses the copy, run `picotool load 16ribs-wired.uf2` and then
`picotool reboot`.

#### Wireless

Double tap reset and drag `16ribs-wireless.uf2` onto the `NICENANO` drive.
An I/O error at the end of the copy is normal.

Test every key before you close it up.

## Case

![Exploded view of the case, window down to bottom shell](../images/exploded.jpg)

1. Melt the 8 inserts into the top frame with your iron.

   ![Top frame from below with the 8 insert spots marked](../images/inserts.jpg)

2. Clip the switches into the plate and press it onto the sockets. If you
   skipped the sockets, solder the switches now.
3. Screw the 4 standoffs to the board from below.
4. Fit the reset cap with its flange inward and the power cap with its wing
   in the wall channel.

   ![Inside the top frame with the reset and power caps fitted](../images/caps.jpg)

5. Slide the board up into the top frame with the plate ears in the wall
   channels, lining the switch and button up with the caps. Screw up
   through the ears.

   ![Board seated in the top frame with the plate ear screws marked](../images/plate-ears.jpg)

6. Put the bottom on and screw up through it.
7. Screw the window onto the standoffs and stick on the feet.

---

Next, the [firmware guide](firmware.md).
