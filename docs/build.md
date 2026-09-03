# Build guide

## Order

**PCB**: upload `production/16ribs-v1-gerbers.zip` to your fab. 1.6mm,
2 layers; black soldermask + ENIG is the intended look under the clear
cover. For JLCPCB assembly of the small parts (reset switch, power
switch, battery connector, hotswap sockets), use the BOM and CPL files
alongside it.

### v1 vs v0.5

The files in `production/` are v1. The photographed builds are v0.5 -
fully working (both are typing daily), with three rough edges v1 fixes.
If you have a v0.5 board, know them:

- **v0.5 controller holes are undersized** (0.762mm finished). Square
  headers and machine-socket tails (0.8mm) don't fit; the controller
  goes in by force, permanently. v1 has 1.0mm holes, and drops the five
  unused bottom-middle holes.
- **v0.5 battery polarity is the opposite of common battery stock** -
  + on the west pin. v1 puts + on the east (controller-side) pin and
  marks both pins on the silk. The battery check below is not optional
  on either revision.
- v0.5 has no polarity, ON or RESET markings; v1 does. On both, the
  power switch only cuts battery power - a wired build's off switch is
  the USB cable.

**Print**: everything in `case/` - top frame, bottom shell, switch
plate, and the two button caps. The STLs are already in print
orientation, just slice them. 0.4 nozzle at 0.08mm layers looks great
for the shells; a 0.2 nozzle makes the little caps crisper. The plate
can be laser-cut from 1.5mm FR4 instead (`16ribs-plate.dxf`).

**Cut**: the cover from 1.6mm clear acrylic (`16ribs-cover.dxf`, 1:1 mm).
There's also a `16ribs-cover.stl` - not for the final cover (a printed one
is opaque, hiding the whole point), but handy as a cheap test-fit before
ordering acrylic.

### Parts

| Qty | Part |
|-----|------|
| 1 | Pro Micro RP2040 (wired) or nice!nano v2 (wireless) |
| 16 | MX-style switches + 1u keycaps |
| 16 | 1N4148 diodes, DO-35 glass |
| 16 | Kailh MX hotswap sockets (or solder switches directly) |
| 1 | nice!view + 1x5 female header (wireless; works wired too) |
| 1 | 301230 LiPo, JST-PH plug (wireless only) |
| 8 | M2 heat-set inserts (OD3.2 x L4) |
| 16 | M2 x 5 button head screws |
| 4 | M2 male-female standoffs, 10mm body |
| 4 | Rubber feet, 6mm stick-on |

The diode footprints also take SOD-123 (e.g. 1N4148W, LCSC C81598), so
the fab can place them if you add a D1-D16 line to the JLC BOM. They
still show through the cover; the glass ones just look better.

## Solder

![board, front](../images/renders/16ribs-board-front.png)
![board, back](../images/renders/16ribs-board-back.png)

Order matters less than you'd think, but this sequence is comfortable:

1. **Diodes** - they're the artwork, so take your time. Cathode band
   (the black stripe on the glass) toward the square pad. The two rib
   fields mirror each other, so the stripes mirror too - that's correct.
2. **Hotswap sockets** on the back, if using them. Switches insert
   rotated 180 in the hotswap orientation.
3. **Controller** - on v0.5 the holes are tight and headers must be
   persuaded in (see v1 vs v0.5). The footprint has 13 rows of holes per
   column and the controller sits ONE ROW DOWN from the top - USB-end
   pins in the second row. The top two corner holes stay empty (on v0.5,
   the five bottom-middle holes too). A top-aligned nice!nano shorts GND
   onto BATT+. The nice!nano's own two small B+/B- holes also stay
   empty. For a wireless build, leave clearance under the controller
   for the battery (about 4mm) and trim the pin tails flush.
4. **Display header** at J1 (standard female header, fits fine), tall
   enough that the display clears the controller stack.
5. **Battery connector, power switch, reset switch** - skip all three
   on a wired build if the fab didn't place them. Never fit a battery
   on a wired build: the RP2040 puts 5V on the pad the nice!nano uses
   for B+.

## Before the battery touches the board

![reset and power controls on the east wall](../images/renders/16ribs-controls.png)

JST battery polarity is not standardized and reversed packs kill
nice!nanos. Every new battery, no exceptions:

1. Continuity check: one JST pin beeps to ground (USB shell), the
   other is +. On v1 that is the west pin to ground and + east
   (controller side, marked `+` on the silk). On v0.5 it is reversed:
   east to ground, + west (key-grid side).
2. Meter the battery plug: ~3.7-4.2V, note which contact is +.
3. Hold the plug against the socket in its insertion orientation: + must
   land on the board's + pin. If it doesn't, STOP - the crimps can be
   released with a pin through the housing windows and swapped.

Then: power switch OFF, plug in, switch ON (toward the front of the
board). The switch must be ON for the battery to charge over USB.

## Flash

See [firmware.md](firmware.md). Short version: double-tap the side
reset button, a USB drive appears (RPI-RP2 wired / NICENANO wireless),
copy the matching .uf2 across. After the first flash, the SYS layer has
a bootloader key and the button retires.

## Case assembly

![exploded view: cover, top frame, plate and switches, PCB, bottom shell](../images/renders/16ribs-exploded.png)

1. Heat-set the 8 inserts into the top frame: 4 in the ring corners
   (from below), 4 above the plate-ear pockets.
2. Clip the switches into the plate, then press the plate+switches into
   the hotswap sockets on the PCB.
3. Screw the 4 standoffs to the PCB's panel holes, studs down, M2x5
   from below - before the module enters the case.
4. Drop the module into the top frame; the plate ears ride the wall
   channels. 4x M2x5 up through the ears into the bezel inserts.
5. Battery (wireless): lead through to the JST, pouch under the
   controller, nothing sharp facing it.
6. Fit the printed caps: reset cap into its round hole (flange inward),
   power cap sleeved over the switch knob with its wing in the wall
   channel. They're captive once the bottom goes on.
7. Bottom shell: tongue into groove, 4x M2x5 up through the counterbores
   into the ring inserts.
8. Acrylic on the standoff studs, 4x M2x5. Feet in their recesses.

One screw size everywhere: 16x M2x5 button head. For a wired build
without the cover, swap the standoffs for M2x5 screws.
