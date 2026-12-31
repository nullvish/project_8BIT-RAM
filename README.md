# CYKA UNO

### An 8-bit discrete DRAM experiment.

![Status](https://img.shields.io/badge/status-experimental-orange)
![Platform](https://img.shields.io/badge/platform-Arduino_Uno-blue)
![Language](https://img.shields.io/badge/language-C%2B%2B-00599C)
![License](https://img.shields.io/badge/license-MIT-green)

> Building Systems. Breaking Systems. Building Systems.

---

## What the hell is CYKA UNO?

CYKA UNO is an attempt to build an 8-bit dynamic memory system from scratch.

No dedicated DRAM IC. No ready-made memory module doing the heavy lifting.

Just capacitors, transistors, logic, and an Arduino Uno acting as the memory controller.

The idea is simple:

**Understand how memory actually works by building one.**

Each bit is represented by an individual charge-storage element. The Arduino coordinates access to these elements through word lines, bit lines, sensing operations, and experimental refresh logic.

This project is an exploration of the fundamentals behind DRAM:

- How electrical charge represents binary information.
- How transistors control access to stored data.
- How memory cells are addressed.
- How data is read and written.
- Why stored charge doesn't last forever.
- Why refresh is necessary.

Eight bits. One byte. 256 possible combinations.

A tiny memory system, built one component at a time.

## Architecture

The current prototype explores the following architecture:

| Component | Responsibility |
|---|---|
| Storage cells | Hold binary states using electrical charge |
| Transistors | Control access to storage elements |
| Word Lines (WL) | Select individual memory positions |
| Bit Line (BL) | Carry data during memory operations |
| Sense Amplifier (SA) | Experimental signal detection |
| Arduino Uno | Memory controller |
| 74HC595 | Additional output and control logic |

The architecture is experimental. The sensing and control mechanisms are still being investigated.

## Hardware

Nothing particularly exotic here.

| Component | Purpose |
|---|---|
| Arduino Uno | Main controller |
| Capacitors | Charge storage |
| Transistors | Access control |
| 74HC595 | Shift register |
| LEDs | Visual debugging |
| Resistors | Current limiting and circuit support |
| Breadboard | Circuit assembly |
| LCD / OLED | Diagnostics |

## Pin Configuration

### Arduino Uno

| Signal | Pin |
|---|---|
| WL0 | D2 |
| WL1 | D3 |
| WL2 | D4 |
| WL3 | D5 |
| WL4 | D6 |
| WL5 | D7 |
| WL6 | D8 |
| WL7 | D9 |
| BL | D10 |
| SA | D11 |
| 74HC595 DATA | D12 |
| 74HC595 CLOCK | D13 |
| 74HC595 LATCH | A0 |

### Display

Two display configurations have been explored:

- LCD using the Adafruit LiquidCrystal library.
- SSD1306 OLED over I2C (`0x3C`).

Display configuration depends on the firmware version.

## Firmware

The Arduino is responsible for coordinating the entire operation.

Current firmware experiments include:

- Word-line selection.
- Bit-line operations.
- Manual read and write.
- Sense-amplifier interaction.
- Shift-register integration.
- Display diagnostics.
- Automatic refresh experiments.

Firmware is organized into separate directories for the controller and diagnostic implementations.

```text
firmware/
├── dram_controller/

```

## Experiments

### The 20 ms Refresh Experiment

One of the first major experiments involved implementing automatic refresh.

An interval of approximately 20 ms was tested.

The results weren't particularly pretty.

Automatic refresh introduced instability, and stored states and LED indications became unreliable after a short period of operation.

Interestingly, the diagnostic configuration with automatic refresh disabled behaved more consistently.

This raised further questions about refresh timing, charge retention, electrical loading, and the interaction between the control and storage circuits.

Still investigating.

**The objective isn't to pretend everything works. It's to understand why it doesn't.**

## Known Problems

There are several things that need attention:

- Charge leakage affects data retention.
- Refresh timing is not yet reliable.
- Sensing circuitry requires improvement.
- Electrical loading affects circuit behaviour.
- Storage and control signals need better isolation.
- Timing characteristics haven't been formally validated.

This is an experimental prototype, not a functional replacement for commercial DRAM.

## What's Next?

The project is still evolving.

Some things on the list:

- Improve charge retention.
- Investigate more reliable sensing circuitry.
- Improve isolation between storage and control signals.
- Develop more consistent refresh logic.
- Document the circuit schematics.
- Investigate hardware simulation.
- Explore expanding the memory architecture.

One step at a time.

## Repository Structure

```text
cyka-uno-8-bit-discrete-dram/
│
├── firmware/
│   ├── dram_controller/
│   
│
├── hardware/
│   ├── circuit/
│   ├── pinout/
│   └── components.md
│
├── documentation/
│   ├── architecture.md
│   ├── experiments.md
│   └── limitations.md
│
├── media/
│   ├── prototype.jpg
│   └── circuit_diagram.png
│
├── README.md
├── LICENSE
└── .gitignore
```

## Disclaimer

CYKA UNO is an educational hardware experiment.

It is intended to explore memory architecture, charge storage, transistor switching, and the fundamental principles behind DRAM.

It is experimental. Its electrical characteristics and reliability have not been formally validated.

## Author

**Vishrut Keshari**

GitHub: [@nullvish](https://github.com/nullvish)

---

<p align="center">
  <b>CYKA UNO</b>
  <br>
  Building Systems. Breaking Systems. Building Systems.
</p>
