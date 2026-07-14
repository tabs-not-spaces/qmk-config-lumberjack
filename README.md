# Lumberjack (QMK) — Cornholius layout

QMK keymap for the [peej/lumberjack](https://github.com/qmk/qmk_firmware/tree/master/keyboards/peej/lumberjack)
(5×12 ortholinear, ATmega328p) that mirrors my **Cornholius** (ZMK) layout.

## Design

The Cornholius is a 4×12 (48-key) board. The Lumberjack is the same layout
**plus an extra top number row**. So:

| Lumberjack physical row | Content |
|---|---|
| Row 0 (top) | Lumberjack's own number row (`` ` `` `1`–`0` `Bksp`) — kept as-is |
| Rows 1–4 | The Cornholius layout, verbatim |

Because the Cornholius reaches its digits through the **RSE** layer, those
numbers are duplicated against the physical number row. This is intentional and
expected.

The physical number row (row 0) is transparent on every non-base layer, so it
always outputs the base number row regardless of which layer is active.

### Layers (indices match the ZMK config)

| # | Name | Purpose |
|---|------|---------|
| 0 | `_QWE` | QWERTY / default |
| 1 | `_LWR` | Lower — symbols |
| 2 | `_RSE` | Raise — numbers / Home / End |
| 3 | `_FUN` | Function keys F1–F12 |
| 4 | `_ARW` | Arrows / word-nav |
| 5 | `_UTL` | Utilities (reset / bootloader) |

### ZMK behaviours reproduced in QMK

| ZMK | QMK implementation |
|---|---|
| `M_BSP` mod-morph (Bksp / Shift→Del) | `BSP_DEL` custom keycode |
| `M_VOL` mod-morph (Vol+ / Shift→Vol−) | `VOL_MRP` custom keycode |
| `M_POUND` mod-morph (`$` / Shift→`£`) | `PND_DLR` custom keycode (Alt+0163, Windows) |
| `M_ESC` tap-dance (Esc / double→Alt+F4) | `TD_ESC_EXIT` tap dance |
| `&bt …` Bluetooth keys | Wired board — mapped to `KC_NO` |
| `&bootloader` / `&sys_reset` | `QK_BOOT` / `QK_RBT` |

## LED indicators

The Lumberjack has two through-hole LEDs (`LED1=C5`, `LED2=C4`). This keymap
treats **LED1 = left**, **LED2 = right** and drives them as:

Per-LED behaviour (layer flash **and** per-hand typing combined):

| Condition | Left LED | Right LED |
|---|---|---|
| Left-hand key held (no left-flash layer) | solid | — |
| Right-hand key held (no right-flash layer) | — | solid |
| Lower (`_LWR`) | flash | (right follows its own rule) |
| Raise (`_RSE`) | (left follows its own rule) | flash |
| `_FUN` / `_ARW` / `_UTL`, or Lower+Raise | flash | flash |

Matrix split: columns 0–4 = left hand, columns 5–9 = right hand.

Tunables at the top of `keymap.c`:

- `LED_LEFT` / `LED_RIGHT` — swap if your LEDs are physically reversed.
- `LED_ACTIVE_LOW` — set to `1` if your LEDs light when the pin is pulled low.
- `LED_FLASH_MS` — half-period of the lower+raise flash.

## Build

```bash
qmk compile -kb peej/lumberjack -km cornholius
```

The compiled `peej_lumberjack_cornholius.hex` in this folder was built against
`qmk_firmware` master (AVR GCC 9.5.0). Firmware size: 16164/28672 bytes (56%).

## Flash

The Lumberjack uses `usbasploader`. Enter the bootloader by any of:

- Hold the **top-left key** (`` ` ``, matrix `[0,0]`) while plugging in USB —
  **Bootmagic Lite** is enabled in this keymap.
- Tap the `_UTL` layer's `QK_BOOT`.
- The PCB reset button.

Then:

```bash
qmk flash -kb peej/lumberjack -km cornholius
```
