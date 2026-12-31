# Firmware — CYKA UNO

The firmware is responsible for controlling the experimental 8-bit memory architecture.

It runs on an Arduino Uno and handles memory operations, serial communication, LED output, and OLED diagnostics.

**Current implementation:** Manual Read / Write — Automatic Refresh Disabled.

---

## 1. Firmware Architecture

The firmware is divided into several functional layers.

| Layer | Responsibility |
|---|---|
| Memory Controller | Coordinates read and write operations |
| Word Line Controller | Selects individual storage positions |
| Bit Line Controller | Transfers data to and from memory |
| Sense Interface | Reads the output from the experimental sensing circuit |
| Shift Register | Drives the 8-bit LED output |
| Display Interface | Displays decimal and binary values |
| Serial Interface | Accepts user commands |

The Arduino acts as the central controller, coordinating these operations.

## 2. Memory Representation

The prototype uses eight individual storage positions.

Each position represents one bit.

```text
             CYKA UNO MEMORY

          +-------------------+
          |                   |
 WL0 ---->|       BIT 0       |
 WL1 ---->|       BIT 1       |
 WL2 ---->|       BIT 2       |
 WL3 ---->|       BIT 3       |
 WL4 ---->|       BIT 4       |
 WL5 ---->|       BIT 5       |
 WL6 ---->|       BIT 6       |
 WL7 ---->|       BIT 7       |
          |                   |
          +-------------------+
                   |
                   |
              BIT LINE
                   |
             SENSE INTERFACE
```

The eight bits form a single byte.

The firmware uses bitwise operations to convert between decimal values and individual binary states.

For example:

```text
Decimal:  42
Binary:   00101010

BIT 7 6 5 4 3 2 1 0
     0 0 1 0 1 0 1 0
```

The memory capacity is:

- 8 bits
- 1 byte
- 256 possible combinations
- Decimal range: 0–255

## 3. Memory Operations

### 3.1 Write Operation

Function: `writeBit(byte i, bool b)`

The write operation stores an individual binary state.

Sequence:

1. Configure the bit line as an output.
2. Set the bit line HIGH or LOW depending on the required state.
3. Activate the corresponding word line.
4. Allow approximately 100 microseconds for the operation.
5. Deactivate the word line.
6. Return the bit line to its input state.

```text
       WRITE OPERATION

       Set BIT LINE
            |
            v
       Set DATA STATE
          HIGH/LOW
            |
            v
       Activate WL[i]
            |
            v
       Wait 100 us
            |
            v
       Deactivate WL[i]
            |
            v
       Release BIT LINE
```

The complete byte is written through:

`writeNumber(byte n)`

This function iterates through all eight positions and extracts individual bits using bitwise shifting.

```cpp
for (byte i = 0; i < 8; i++) {
    writeBit(i, (n >> i) & 1);
}
```

The least significant bit is written first.

### 3.2 Read Operation

Function: `readBit(byte i)`

The read operation attempts to determine the stored state of an individual memory position.

Sequence:

1. Configure the bit line as an output.
2. Pull the bit line LOW.
3. Release the bit line by switching it to input mode.
4. Activate the selected word line.
5. Wait approximately 30 microseconds.
6. Read the sense amplifier input.
7. Use the sensed value to drive the bit line again.
8. Allow approximately 100 microseconds for the restoration attempt.
9. Deactivate the word line.
10. Release the bit line.

```text
        READ OPERATION

        Precharge BL LOW
               |
               v
          Release BL
               |
               v
         Activate WL[i]
               |
               v
          Wait 30 us
               |
               v
          Read SA
               |
               v
        Capture DATA
               |
               v
       Drive BL with DATA
               |
               v
        Wait 100 us
               |
               v
         Deactivate WL
```

The complete byte is reconstructed using:

`readNumber()`

Each sensed bit is placed into its corresponding position using bitwise OR and shifting.

**Note:** The restoration sequence is experimental. Its effectiveness depends on the actual storage-cell and sensing circuitry. It has not yet been validated as a conventional destructive-read DRAM restoration mechanism.

## 4. Output System

### 4.1 74HC595 LED Interface

Function: `updateLEDs(byte n)`

The 74HC595 shift register is used to drive eight LED outputs.

The Arduino transfers the byte using three control signals:

- DATA — D12
- CLOCK — D13
- LATCH — A0

The `shiftOut()` function transmits the eight-bit value using MSB-first transmission.

The LEDs provide a visual representation of the current output value.

### 4.2 OLED Interface

The firmware uses an SSD1306 OLED display over I2C.

Configuration:

```cpp
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C
```

The display presents:

- Project identification.
- Decimal representation.
- Binary representation.

The `showOutput()` function updates both the LED interface and OLED display.

## 5. Serial Communication

The firmware provides a basic serial interface at 9600 baud.

Two commands are supported.

| Input | Operation |
|---|---|
| `0–255` | Write a decimal value into memory |
| `r` | Manually read the current memory contents |

Example:

```text
========================
      CYKA UNO RAM
========================
Enter 0-255 to STORE
Enter r to READ
Automatic refresh: OFF
```

Example write:

```text
Input: 42

SUCCESS! Stored: 42
```

Example read:

```text
Input: r

Memory value: 42
```

### Automatic Input Submission

The firmware uses a 400 ms inactivity timeout.

When a numeric input is received, the timer is updated.

If no additional digits arrive within 400 ms, the firmware automatically submits the entered number.

This avoids requiring the user to press Enter after every operation.

The input buffer supports a maximum of three digits.

## 6. Initialization

During startup, the firmware performs the following operations:

1. Initializes serial communication.
2. Configures all eight word lines as outputs.
3. Initializes the bit line and sense interface.
4. Configures the 74HC595 control pins.
5. Initializes the OLED display.
6. Writes zero to all eight memory positions.
7. Updates the display and LED outputs.
8. Prints the serial command instructions.

The initial memory state is therefore set to:

```text
00000000
```

## 7. Refresh Mechanism

**Automatic refresh is currently disabled.**

An experimental refresh interval of approximately 20 ms was previously investigated.

However, automatic refresh introduced instability during testing. Stored states and LED indications became unreliable.

For the current firmware version, memory operations are performed manually.

This makes the prototype easier to investigate without introducing additional timing behaviour from an automatic refresh loop.

The restoration attempt inside `readBit()` is separate from periodic automatic refresh.

## 8. Known Limitations

The current firmware has several limitations:

- No automatic refresh mechanism.
- Charge retention has not been formally characterized.
- Read and restoration timing is experimental.
- Sense-amplifier behaviour depends on external hardware.
- No memory error detection or correction.
- No independent verification of written data.
- Startup initialization overwrites the existing memory state with zero.
- Serial input is limited to three digits.

The Arduino Uno is also responsible for timing, control, and diagnostics, which limits the speed and scalability of the architecture.

## 9. Firmware Files

```text
firmware/
│
├── README.md
│
├── dram_controller.ino


## 10. Current Status

| Feature | Status |
|---|---|
| Individual bit write | Implemented |
| Eight-bit write | Implemented |
| Individual bit read | Implemented |
| Eight-bit read | Implemented |
| Serial input | Implemented |
| Manual read command | Implemented |
| 74HC595 LED output | Implemented |
| OLED diagnostics | Implemented |
| Automatic refresh | Disabled |
| Reliable charge retention | Under investigation |
| Validated DRAM restoration | Not yet achieved |

---

**CYKA UNO — Firmware**

Building Systems. Breaking Systems. Building Systems.
