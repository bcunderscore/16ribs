# Firmware

Both builds ship with the same default keymap. It has four layers, and
double tapping 0 cycles through them. The display shows which one you're
on. It's only a starting point, so remap it however you like.

![The four default layers. NUM, FN, SYS and MAC](../images/layers.png)

![The nice!view showing the ribcage, the layer and the EKG](../images/display.jpg)

The default SYS layer has a bootloader key, so after the first flash you
won't need the reset button. Keep one somewhere if you remap.

## Wired

Open [vial.rocks](https://vial.rocks) with the board plugged in and change
anything you want.

If you want the default layer cycle on 0, Vial needs a one time setup.

1. Open Tap Dance and pick entry 0.
2. Set tap to `KP_0`, hold to `MO(1)` and double tap to `USER00`.
3. Put `TD(0)` on the bottom left key of layer 0.

If you flash a new build and the keymap doesn't change, go to Security and
Reset Keymap. Vial keeps its own copy.

## Wireless

Open [zmk.studio](https://zmk.studio) over USB and change anything you
want. The default layer cycle works out of the box.

In the default keymap, the top row of SYS picks Bluetooth profiles 1 to 5. Pick an empty
one and pair from your computer. If it keeps reconnecting, forget the board
on your computer, clear the profile and pair again.

## Source

QMK lives in `firmware/qmk` and ZMK in `firmware/zmk`. You only need them
to change things the keymap editors can't, like sleep or the display.
