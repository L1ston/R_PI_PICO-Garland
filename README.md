# Garland

Firmware for a small garland controller on a Raspberry Pi Pico (RP2040). One button cycles three effects across a row of LED channels. Channels are a pin list, and each effect is a table of frames, so the wiring and the patterns are not copied through the main loop.

This is a 3.3 V GPIO controller. It can light individual LEDs directly. A 12 V strip needs a MOSFET on each channel. It does not switch mains.

## Hardware

| Signal | Pico pin | Connection |
| --- | --- | --- |
| Button | GP19 | Momentary switch to GND |
| Channel 1 | GP15 | LED or MOSFET gate |
| Channel 2 | GP8 | LED or MOSFET gate |
| Channel 3 | GP4 | LED or MOSFET gate |
| Channel 4 | GP16 | LED or MOSFET gate |
| Channel 5 | GP20 | LED or MOSFET gate |
| Channel 6 | GP0 | LED or MOSFET gate |

The button uses the internal pull-up, so a press reads low. No external resistor is required.

Outputs are active-high. For one LED per channel, wire Pico pin, then a series resistor (330 Ω is a safe start), then the LED anode, and the cathode to GND. A Pico GPIO cannot feed a garland strip: put a logic-level N-channel MOSFET on the low side of each channel, tie the strip supply ground to the Pico ground, and do not take strip current from the Pico 3.3 V pin.

GP0 is channel 6. UART is left unused so that pin stays a plain output.

Channel order in the firmware is the physical order along the garland, not numeric GPIO order. The list lives in `channel_pins` at the top of `Garland/garland.c`. If a channel is not wired, delete its pin. The chase effect spends one frame on every entry, including a pin with nothing attached.

A frame is a single byte, so the list holds at most eight pins.

## Effects

The button steps to the next effect and shows its first frame on that press. Each frame is held for 500 ms (`FRAME_PERIOD_US`).

| Button order | Effect | Frames |
| --- | --- | --- |
| 1 | Alternate | Even channels, then odd channels |
| 2 | Chase | One channel at a time, in `channel_pins` order |
| 3 | Blink | Every channel on, then every channel off |

After Blink, the button returns to Alternate.

## Build

Install the Pico SDK (2.0 or newer; this tree was last built with 2.2.0) and the Arm embedded toolchain, then point `PICO_SDK_PATH` at the SDK. On Debian or Ubuntu:

```bash
sudo apt install cmake gcc-arm-none-eabi libnewlib-arm-none-eabi libstdc++-arm-none-eabi-newlib build-essential python3 git
git clone https://github.com/raspberrypi/pico-sdk.git --branch 2.2.0 --recurse-submodules
export PICO_SDK_PATH="$PWD/pico-sdk"
```

Configure and build from `Garland/`:

```bash
cd Garland
cmake -S . -B build
cmake --build build -j
```

The image to flash is `Garland/build/garland.uf2`. The `build/` directory is generated and is not part of the repository.

## Flash

1. Hold the BOOTSEL button on the Pico and plug it into USB.
2. Copy `Garland/build/garland.uf2` onto the `RPI-RP2` drive that appears.
3. The board reboots into the garland program. The first effect starts immediately, without waiting for a frame interval.

## Changing patterns

Timing and the pin list are the constants at the top of `Garland/garland.c`.

To add an effect, fill a `uint8_t` array with one byte per frame and append an `effect_t` to `effects`. Bit 0 of a frame drives the first pin in `channel_pins`, bit 1 the second pin, and so on. A set bit turns that channel on. `build_effects()` fills the three built-in patterns from the pin count, so Alternate, Chase, and Blink follow the list if you add or remove a pin.
