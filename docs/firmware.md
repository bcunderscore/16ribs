# Firmware

Both builds come with the same default keymap. Double tap the bottom left
key to cycle through its four layers, and the display shows which one
you're on. Wired needs the Vial setup below first. Remap anything you like.

![The four default layers. NUM, FN, SYS and MAC](../images/layers.png)

![The nice!view showing the ribcage, the layer and the EKG](../images/display.jpg)

## Wired

Open [vial.rocks](https://vial.rocks) with the board plugged in.

To get the layer cycle, Vial needs a one time setup.

1. Open Tap Dance and pick entry 0.
2. Set tap to `KP_0`, hold to `MO(1)` and double tap to `USER00`.
3. Put `TD(0)` on the bottom left key of layer 0.

If a new flash doesn't change the keymap, go to Security and Reset Keymap.
Vial keeps its own copy.

## Wireless

Open [zmk.studio](https://zmk.studio) over USB. The layer cycle works as is.

The top row and the first key of row 2 on SYS pick Bluetooth profiles 1
to 5. Row 2 right clears the profile. Pick an empty one and pair from your
computer. If it keeps reconnecting, forget the board on your computer,
clear the profile and pair again.

## Source

QMK is in `firmware/qmk` and ZMK in `firmware/zmk`, for anything the
editors can't change, like sleep or the display.
