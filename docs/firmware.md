# Firmware

Two stacks, one keyboard. The wired build runs QMK with Vial; the wireless
build runs ZMK. Both share the same four-layer keymap, the same display
design, and the same habits - if you can drive one, you can drive the other.

## Keymap (both builds)

| Layer | Get there | Contents |
|-------|-----------|----------|
| `NUM` | home | standard numpad |
| `FN`  | hold 0 | F1-F9 mirroring the numpad positions (F7 sits where 7 is), volume column, media bottom row |
| `SYS` | hold 0, then hold next-track | bootloader and reboot keys on both builds; BT profile select 1-5 and clear on wireless |
| `MAC` | hold `.` | cmd-X/C/V/Z, select-all/find/new-tab/close-tab, screenshots, Spotlight, lock |

Double-tapping the 0 key latches the next layer in a cycle
(NUM > FN > SYS > MAC > NUM) and the display names where you landed. On
wireless this is built into the firmware; on wired it's a one-time Vial
setup (below), because Vial insists on owning tap dances itself.

The `SYS` layer means routine flashing never needs the physical reset
button: latch to SYS, hit the bootloader key (where 1 lives), and the
board mounts as a USB drive.

## Wired build - QMK + Vial

Lives in `firmware/qmk/`. Build against a
[vial-qmk](https://github.com/vial-kb/vial-qmk) checkout:

    ln -s "$(pwd)/firmware/qmk" <vial-qmk>/keyboards/16ribs
    make 16ribs:vial

Flash: enter the bootloader (SYS-layer key, or double-tap the side reset
button) and the board mounts as `RPI-RP2`; copy `16ribs_vial.uf2` onto it.
macOS sometimes refuses the copy - `picotool load` + `picotool reboot` is
the reliable alternative.

Matrix: cols GP4-GP7, rows GP8/GP28/GP26/GP27, COL2ROW.

Vial notes:

- Vial stores the live keymap in EEPROM, which shadows the compiled
  defaults. After flashing a build with keymap changes, use Security >
  Reset Keymap (unlock: hold the two top corner keys) to load them.
- The double-tap layer cycle: in the Tap Dance tab set entry 0 to
  tap `KP_0` / hold `MO(1)` / double-tap `USER00` (the CYCLE keycode),
  term 200ms, then assign `TD(0)` to the bottom-left key on layer 0.

## Wireless build - ZMK

`firmware/zmk/` is a complete zmk-config: the `sixteenribs` shield (matrix
+ physical layout) and `ribs_view` (the custom display, stacked on the
stock `nice_view_adapter`).

Build with ZMK's GitHub Actions (`build.yaml` is ready) or locally:

    west build -s app -b "nice_nano@2.0.0//zmk" -S studio-rpc-usb-uart -- \
      -DSHIELD="sixteenribs nice_view_adapter ribs_view" \
      -DZMK_CONFIG=/path/to/16ribs/firmware/zmk/config

(ZMK renamed the board under Zephyr's hardware model v2 - `nice_nano_v2`
no longer exists.)

Flash: bootloader (SYS-layer key or double-tap reset), board mounts as
`NICENANO`, copy `zmk.uf2` across. The cp may report an I/O error as the
drive reboots itself mid-copy; the flash still lands.

Bluetooth: five profiles, managed from the SYS layer (select 1-5 on the
top row, clear-current on the `+` key). Selecting an empty profile starts
advertising; pair from the host and that bond lives in the slot. Hopping
between paired profiles is near-instant. If a connection ever loops
forever, forget the device on both sides - host Bluetooth settings AND
clear the profile - then re-pair.

ZMK Studio works over USB for live keymap editing: open zmk.studio,
pick the `16ribs` serial port, and the 4x4 grid appears. Studio's edits
persist on the board on top of the compiled keymap.

## The displays

Both nice!view screens render the same portrait design in the same font
(unscii-8): status row up top, the ribcage, the board name, an EKG trace,
and the current layer's name at the bottom.

- The EKG is a bedside-monitor sweep - write head, erase gap, one PQRST
  complex per keypress, beats queueing under fast typing. When the trace
  drains flat the animation parks (and the gap seals), so an idle board
  spends nothing on it; the next keypress wakes it.
- Wireless shows battery (with charge bolt), the active output (USB /
  BLE / advertising), and the five profile slots: ring = a device is
  paired there, filled disc = active slot, bare digit = empty.
- Wired shows the USB icon - the only status a wired board has.

Under the hood they differ completely: QMK has no Sharp memory-LCD
support, so the wired driver (`niceview.c`) bit-bangs the panel protocol
directly; the wireless side (`ribs_view`) is an LVGL widget on stock ZMK,
redrawn from battery/BLE/layer events. Implementation notes live in the
source comments of each.

## Pinout

By controller-footprint pad (numbered down the left column then the
right; the controller seats one row down from the top of the footprint):

| Pad | RP2040 | nice!nano | Net |
|-----|--------|-----------|-----|
| 2   | GP0    | P0.06     | nice!view CS |
| 6   | GP2    | P0.17     | nice!view MOSI |
| 7   | GP3    | P0.20     | nice!view SCK |
| 8-11 | GP4-GP7 | P0.22 / P0.24 / P1.00 / P0.11 | Col 1-4 |
| 12  | GP8    | P1.04     | Row 1 |
| 25  | GP28   | P0.29     | Row 2 |
| 23  | GP26   | P1.15     | Row 3 |
| 24  | GP27   | P0.02     | Row 4 |
| 28  | RUN    | RST       | reset button |
| 30  | 5V     | B+        | battery, via the power switch |

That last row is the reason battery and wired controller must never
coexist: the battery pad is B+ on a nice!nano but 5V on the RP2040.
The display header's pin order, west to east: MOSI, SCK, VCC, GND, CS.
