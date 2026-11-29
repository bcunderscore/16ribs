# 16ribs

I was inspired by TMRZ-1's first design, the
[36ribs](https://github.com/TMRZ-1/36ribs). So behold, the 16ribs. A 16 key
macropad companion.

It uses a Pro Micro RP2040 for wired or a nice!nano for wireless. Both can
drive a nice!view with a custom UI showing the ribcage artwork, the active
layer and an EKG that beats when you type. It also has an external power
switch and reset button.

![16ribs, a 4x4 macropad in a black case with a clear window over the display](images/hero.jpg)

| | Wired | Wireless |
|--|--|--|
| Controller | Pro Micro RP2040 | nice!nano v2 |
| Firmware | QMK with Vial | ZMK |
| Keymap editor | [vial.rocks](https://vial.rocks) | [zmk.studio](https://zmk.studio) |
| Battery | none | 301230 LiPo |

## Make one

1. [Order](docs/order.md) the PCB and parts, and print the case
2. [Build](docs/build.md) it
3. [Flash and remap](docs/firmware.md)

Files are on the [latest release](https://github.com/bcunderscore/16ribs/releases/latest).

## License

MIT, see [`LICENSE`](LICENSE). `firmware/` is GPL-2.0-or-later as QMK and
ZMK require. Ribcage artwork (c) 2025 TMRZ-1, MIT.
