# 16ribs

Inspired by TMRZ-1's first design, the [36ribs](https://github.com/TMRZ-1/36ribs).
A 16 key macropad companion with MX hotswap sockets and a 3D printed case
with a clear window.

Run it wired on a Pro Micro RP2040 or wireless on a nice!nano. Both drive a
nice!view with a custom UI showing the ribcage art, your active layer and an
EKG that beats as you type. The power switch and reset button sit on the
side, so you can reach them with the case closed.

It's mostly through hole soldering and takes an hour or two, so it makes a good
first build.

![16ribs, a 4x4 macropad in a black case with a clear window over the display](images/hero.jpg)

Build it one of two ways. Same board, same case.

| | Wired | Wireless |
|--|--|--|
| Controller | Pro Micro RP2040 | nice!nano v2 |
| Firmware | QMK with Vial | ZMK |
| Keymap editor | [vial.rocks](https://vial.rocks) | [zmk.studio](https://zmk.studio) |
| Battery | none | 301230 LiPo |

## Make one

1. [Order](docs/order.md) the board, parts and case
2. [Build](docs/build.md) it, wired or wireless
3. [Firmware](docs/firmware.md) for the keymap and Bluetooth

Gerbers, case files and firmware are all on the
[latest release](https://github.com/bcunderscore/16ribs/releases/latest).

## License

MIT, see [`LICENSE`](LICENSE). `firmware/` is GPL-2.0-or-later as QMK and
ZMK require. Ribcage artwork (c) 2025 TMRZ-1, MIT.
