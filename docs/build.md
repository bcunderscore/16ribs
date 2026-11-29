# Build

Solder the PCB for your build, then close it up in the case.

1. [PCB](#1-pcb), [wired](#wired) or [wireless](#wireless)
2. [Case](#2-case)

## 1. PCB

### Wired

#### Diodes and sockets

Diodes go on the front with the stripe toward the square pad. Sockets go on
the back, if JLC didn't place them. Solder the power switch and battery
connector too, if JLC didn't. They do nothing on a wired build, but the case
expects the switch.

![Through hole diodes with the stripe toward the square pad](../images/diodes.jpg)

#### Controller and display header

The Pro Micro RP2040 fills every hole in the footprint. Then solder the
1x5 header for the nice!view.

<!-- TODO(Bryce): which side faces up, and pins or sockets -->

Never plug a battery into a wired build. The Pro Micro puts 5V on the
battery connector and will damage the battery.

![Pro Micro RP2040 filling every hole, display header beside it](../images/controller-wired.jpg)

#### Flash and test

Double tap reset and drag `16ribs-wired.uf2` onto the `RPI-RP2` drive.
Test every key before you close it up.

If macOS refuses the copy, run `picotool load 16ribs-wired.uf2` and then
`picotool reboot`.

Then move on to the [case](#2-case).

### Wireless

#### Diodes and sockets

Diodes go on the front with the stripe toward the square pad. Sockets go on
the back, if JLC didn't place them. Solder the power switch and battery
connector too, if JLC didn't.

![Through hole diodes with the stripe toward the square pad](../images/diodes.jpg)

#### Controller and display header

The nice!nano is one pin shorter than the footprint. Seat it one row down
and leave the two top corner holes empty, along with its small B+ and B-
holes. Leave about 4 mm under it for the battery and cut the pin tails
flush. Then solder the 1x5 header for the nice!view.

<!-- TODO(Bryce): which side faces up, and pins or sockets -->

![nice!nano seated one row down with a gap underneath for the battery](../images/controller-wireless.jpg)

#### Flash and test

Double tap reset and drag `16ribs-wireless.uf2` onto the `NICENANO` drive.
Test every key before you close it up.

If the copy ends with an I/O error, ignore it. The flash still worked.

#### Battery

Check the battery plug with a meter before you connect it. JST polarity
isn't standard and a reversed battery kills the nice!nano. Plus on the
board is the pin closest to the controller.

Set the power switch to off, plug in the battery, then switch it on. On is
toward the front of the board. It has to be on to charge over USB.

![The battery plug next to J2 before it goes in](../images/battery.jpg)

Then move on to the [case](#2-case).

## 2. Case

![Exploded view of the case, window down to bottom shell](../images/exploded.jpg)

1. Melt the 8 inserts into the top frame with your iron.

   ![Top frame from below with the 8 insert spots marked](../images/inserts.jpg)

2. Clip the MX switches into the plate and press it onto the sockets.
3. Screw the 4 standoffs to the board from below.
4. Drop the board into the top frame with the plate ears in the wall
   channels, and screw up through the ears.

   ![Board seated in the top frame with the plate ear screws marked](../images/plate-ears.jpg)

5. Fit the reset cap with its flange inward.
6. Fit the power cap with its wing in the wall channel.

   ![Inside the top frame with the reset and power caps fitted](../images/caps.jpg)

7. Wireless only. Tuck the battery under the controller, away from anything
   sharp.
8. Put the bottom on and screw up through it.
9. Screw the window onto the standoffs and stick on the feet.

---

Next, set up your keymap in the [firmware guide](firmware.md).
