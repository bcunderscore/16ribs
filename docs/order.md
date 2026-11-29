# Order

All the files are on the
[latest release](https://github.com/bcunderscore/16ribs/releases/latest).

![Every part laid out before the build](../images/kit.jpg)

## PCB

Send `16ribs-v1-gerbers.zip` to any fab.

| Setting | Pick |
|---------|------|
| Layers | 2 |
| Thickness | 1.6 mm |
| Color | any |
| Finish | any. ENIG looks best but costs more |

JLCPCB can also solder the hotswap sockets, power switch, reset button and
battery connector. Turn on PCB Assembly and upload `16ribs-v1-jlc-bom.csv`
and `16ribs-v1-jlc-cpl.csv`. The board grows to 114.3 x 86.2 mm because JLC
adds edge rails. Tick the option to remove them, or snap them off yourself.

### Parts

| Qty | Part | Notes |
|-----|------|-------|
| 1 | Pro Micro RP2040 or [nice!nano v2](https://typeractive.xyz/products/nice-nano) | the headers it comes with work |
| 1 | [EZ-Solder Machine Sockets and Headers](https://typeractive.xyz/products/ez-machine-sockets-and-headers) | optional. Only worth it on a nice!nano with a battery, since it leaves room underneath |
| 1 | [nice!view](https://typeractive.xyz/products/nice-view) and a 1x5 female header | optional, recommended for the custom UI |
| 16 | 1N4148 diodes | through hole or SOD-123. Through hole looks best under the window |
| 16 | MX switches and keycaps | |
| 1 | [301230 LiPo](https://typeractive.xyz/products/lithium-battery-110mah?variant=46118748291303) with a JST PH plug | wireless only. The black short lead version fits best |
| 16 | Kailh MX hotswap sockets | optional. JLC can place |
| 1 | SKRTLAE010 reset button | JLC can place |
| 1 | MSK12C02 power switch | JLC can place |
| 1 | JST PH battery connector | JLC can place |

JLC often runs out of the sockets and the battery connector. If so, untick
them and solder them yourself.

Every reference is in `16ribs-v1-bom.csv`.

## Case

Print these from `16ribs-case.zip`.

- Top frame
- Bottom shell
- Switch plate
- Reset and power caps

Cut the window from 1.6 mm clear acrylic using `16ribs-cover.dxf` in the same zip.

### Hardware

| Qty | Part |
|-----|------|
| 8 | M2 heat-set inserts, 3.2 x 4 mm |
| 16 | M2 x 5 screws |
| 4 | M2 x 10 mm standoffs |
| 4 | 6 mm round rubber feet |

## Tools

- Soldering iron and solder
- Flush cutters
- M2 screwdriver
- Multimeter, wireless only

---

Next, the [build guide](build.md).
