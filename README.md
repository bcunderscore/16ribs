# 16ribs

![16ribs](images/renders/16ribs-hero.png)

A 16-key macropad where the diodes are the decoration - laid out as ribs
over a ribcage silkscreen, under a clear acrylic cover. Companion to
[36ribs](https://github.com/TMRZ-1/36ribs) by TMRZ-1, whose ribcage
artwork and case style it borrows with thanks.

![wired build](images/16ribs-wired.jpg)

One PCB, two builds:

- **Wired** - Pro Micro RP2040, QMK + Vial
- **Wireless** - nice!nano v2, ZMK + ZMK Studio, nice!view display,
  301230 battery

Both drive a nice!view showing the ribcage, the active layer, and an EKG
that beats when you type. The wireless one adds battery, output, and all
five Bluetooth profiles.

![wireless build](images/16ribs-wireless.jpg)

## Building one

- **[Build guide](docs/build.md)** - ordering, parts, soldering,
  assembly. Production files are v1; read the v1 vs v0.5 notes.
- **[Firmware](docs/firmware.md)** - keymap, building, flashing,
  Bluetooth, ZMK Studio and Vial, pinout.

Ready-to-order gerbers and JLCPCB assembly files are in
[`production/`](production/). Printable case parts and laser-cut files
are in [`case/`](case/).

## License

MIT (see [`LICENSE`](LICENSE)), except `firmware/` which is
GPL-2.0-or-later as QMK and ZMK require. The ribcage artwork is
(c) 2025 TMRZ-1, MIT.
