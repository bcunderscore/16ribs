# Order

Everything is on the
[latest release](https://github.com/bcunderscore/16ribs/releases/latest).
Order the board first, it takes the longest to arrive.

![Every part laid out before the build](../images/kit.jpg)

## The board

Send `16ribs-v1-gerbers.zip` to any fab.

| Setting | Pick |
|---------|------|
| Layers | 2 |
| Thickness | 1.6 mm, the case is sized for it |
| Color | any |
| Finish | any. ENIG looks best but costs more |

JLCPCB can solder the hotswap sockets, power switch, reset button and battery connector for you.
Turn on PCB Assembly and upload `16ribs-v1-jlc-bom.csv` and
`16ribs-v1-jlc-cpl.csv` from `production/`. The board size jumps to
114.3 x 86.2 when you do. That's edge rails for their assembly line. Tick
the option to have JLC remove them, or snap them off yourself.

## Parts

### Board parts

| Qty | Part | Notes |
|-----|------|-------|
| 1 | Pro Micro RP2040 or nice!nano v2 | wired or wireless |
| 1 | nice!view and a 1x5 female header | |
| 16 | 1N4148 diodes | through hole or SOD-123. Through hole looks best under the window |
| 16 | MX switches and keycaps | |
| 1 | 301230 LiPo with a JST PH plug | wireless only |
| 16 | Kailh MX hotswap sockets | JLC can place |
| 1 | SKRTLAE010 reset switch | JLC can place |
| 1 | MSK12C02 power switch | JLC can place |
| 1 | JST PH battery connector | JLC can place |

JLC often runs out of the hotswap sockets and the battery connector. If
they do, untick them and solder them yourself. They're easy by hand.

### Case hardware

| Qty | Part |
|-----|------|
| 8 | M2 heat-set inserts, 3.2 x 4 mm |
| 16 | M2 x 5 screws |
| 4 | M2 x 10 mm standoffs |
| 4 | 6 mm round rubber feet |

<!-- TODO(Bryce): store links for the nice!view, the 301230 LiPo and the inserts -->

The full list with every reference is `production/16ribs-v1-bom.csv`.

## The case

Print these from `case/`. The STLs are already oriented.

- Top frame
- Bottom shell
- Switch plate
- Reset and power caps

<!-- TODO(Bryce): print material and supports -->

Cut the window from 1.6 mm clear acrylic using `16ribs-cover.dxf`.

## Tools

- Soldering iron and solder. The iron sets the inserts too
- Flush cutters
- M2 screwdriver
- Multimeter, wireless only

---

Next, put it together with the [build guide](build.md).
