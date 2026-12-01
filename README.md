# KIES 75%

83-key exploded 75% hot-swap mechanical keyboard built around a Seeed Studio XIAO RP2040, PCA9555PW I2C GPIO expander, 83 SK6812MINI-E reverse-mount ARGB LEDs, and a 0.96" White SSD1306 I2C OLED display.

Designed around a 2-layer PCB (hand-solderable SMD passives, diodes, hot-swap sockets, and LEDs) inside a snap-fit 3D-printed case with flip-out kickstand feet.

---

## Images

### Assembled 3D Model

![Assembled 3D Model](images/assembled_3d.png)

| OLED Status Screen | Close-Up Keycaps | Bottom Kickstands & Rubber Pads |
|---|---|---|
| ![OLED Status Screen](images/oled_screen.png) | ![Close-Up Keycaps](images/closeup_keys.png) | ![Bottom Kickstands & Rubber Pads](images/case_bottom_feet.png) |

### 3D PCB Renders

| Top View | Bottom View |
|---|---|
| ![PCB Top](images/pcb_top.png) | ![PCB Bottom](images/pcb_bottom.png) |

### Schematics

- [Top-Level Schematic (SVG)](images/kies.svg)
- [Per-Key RGB LED Matrix (SVG)](images/kies-RGB_LEDs.svg)

| Top-Level Schematic | Per-Key ARGB Matrix |
|---|---|
| ![Top-Level Schematic](images/schematic_main.png) | ![Per-Key RGB LED Matrix](images/schematic_rgb.png) |

---

## Firmware Flow

```mermaid
flowchart TD
    USB["USB-C (5V & HID)"] --> RP2040["XIAO RP2040 (firmware/src/main.cpp)"]
    RP2040 --> INIT["Init I2C1 (GP6/GP7 @ 400kHz), PCA9555, SSD1306, NeoPixel"]
    INIT --> LOOP["Main Loop"]
    LOOP --> SCAN["Scan 15 Columns via PCA9555 (0x20) + Read 6 Rows (5ms debounce)"]
    SCAN --> HID["Send USB HID Keycodes & Media Keys"]
    SCAN --> RGB["Update SK6812MINI-E via 74AHCT1G125 (GP3)"]
    SCAN --> OLED["Update SSD1306 OLED (0x3C): Layer, WPM, RGB Mode, Caps"]
    OLED --> LOOP
```

---

## Hardware & Pinout

### U1: Seeed Studio XIAO RP2040

| XIAO Pin | RP2040 GPIO | Net | Function |
|---|---|---|---|
| `D0` (`Pin 1`) | `GP26` | `/ROW0` | Matrix Row 0 (`Esc` - `Del`) |
| `D1` (`Pin 2`) | `GP27` | `/ROW1` | Matrix Row 1 (`` ` `` - `Home`) |
| `D2` (`Pin 3`) | `GP28` | `/ROW2` | Matrix Row 2 (`Tab` - `PgUp`) |
| `D3` (`Pin 4`) | `GP29` | `/ROW3` | Matrix Row 3 (`Caps` - `PgDn`) |
| `D7` (`Pin 14`) | `GP1` | `/ROW4` | Matrix Row 4 (`LShift` - `End`) |
| `D6` (`Pin 7`) | `GP0` | `/ROW5` | Matrix Row 5 (`LCtrl` - `Right`) |
| `D4` (`Pin 5`) | `GP6` | `/I2C_SDA` | Shared I2C1 Data (`PCA9555` + `SSD1306`) |
| `D5` (`Pin 6`) | `GP7` | `/I2C_SCL` | Shared I2C1 Clock (`400 kHz`, `4.7k` pull-ups) |
| `D10` (`Pin 11`) | `GP3` | `/RGB_DATA` | 3.3V data into `74AHCT1G125` buffer -> `SK6812MINI-E` |

### J1: 0.96" White SSD1306 I2C OLED (`0x3C`)

| Pin | PCB Net | OLED Pin |
|---|---|---|
| 1 | `GND` | `GND` |
| 2 | `+3V3` | `VCC` |
| 3 | `/I2C_SCL` | `SCL` |
| 4 | `/I2C_SDA` | `SDA` |

---

## Repository Structure

```text
├── BOM.csv            # Full build BOM with shipping & totals (matches LCSC cart)
├── JOURNAL.md         # Build log & development notes
├── LICENSE            # MIT License
├── README.md
├── cad/               # Full assembly STEP/F3D source CAD + print-ready STL/3MF files
├── firmware/          # PlatformIO / Arduino-Pico keyboard firmware
│   ├── platformio.ini
│   └── src/
│       ├── config.h   # Pin definitions, I2C addresses, debounce & brightness limits
│       ├── keymap.h   # 6x15 base/Fn keymaps and LED index table
│       └── main.cpp   # Matrix scanner, USB HID, SK6812MINI-E effects, SSD1306 UI
├── images/            # CAD renders, KiCad PCB renders, and schematics
└── pcb/               # KiCad 10 project + jlcpcb/ Gerbers, drills, LCSC BOM & CPL
```

- **Full 3D Assembly & Source CAD:** [`cad/kies_full_assembly.step`](cad/kies_full_assembly.step) | [`cad/kies_full_assembly.f3d`](cad/kies_full_assembly.f3d)
- **Build Journal & BOM:** [`JOURNAL.md`](JOURNAL.md) | [`BOM.csv`](BOM.csv)
