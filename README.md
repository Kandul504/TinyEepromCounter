# Tiny EEPROM Counter

A step counter library for Arduino and other microcontrollers with limited EEPROM, such as the ATtiny and ATmega series. It spreads writes across several EEPROM cells so no single cell wears out as quickly.

## Features

- **Zero metadata overhead**
    Every allocated EEPROM cell stores a count value. There are no sequence headers or CRCs
- **Wear leveling**
    Writes rotate through a ring of EEPROM cells, which extends the memory's lifespan
- **Small footprint**
    Built for microcontrollers with very little flash and SRAM
- **Break detection on boot**
    The library rebuilds its state and write position by finding where the stored sequence breaks

## How it works

`Tiny Eeprom Counter` writes to a ring buffer in which consecutive values increase by a fixed stride, `step`. The stride must be a power of two.

On `begin()`, the library scans the slots for the point where `mem[i] + step != mem[i + 1]`. The slot just before that break is the last written position, `head`.

## Constraints

To detect breaks reliably, the parameters must satisfy: $\text{slots} \times \text{step} < 256$

| Parameter | Constraint | Default |
| --------- | ---------- | ------- |
| step | Must be a power of 2 and $\ge 2$ | 16 |
| slots | Must be $\ge 2$ and $\text{slots} \times \text{step} < 256$ | 15 |

## Hardware EEPROM lifetime

Microchip AVR EEPROM cells are typically rated for at least 100,000 write/erase cycles.

By distributing writes across multiple EEPROM slots, the ring buffer increases the total number of supported writes approximately proportionally to the number of slots:

\[
\text{Total lifetime writes} \approx \text{slots} \times 100\,000
\]

Examples:

- 1 slot: approximately 100,000 writes.
- 16 slots: approximately 1,600,000 writes.
- 15 slots: approximately 1,500,000 writes.

The `step` parameter controls the increment between consecutive counter values. It does not directly affect EEPROM endurance or write frequency.

Each call to `advance()` or successful `write()` performs one EEPROM update operation, regardless of the configured step.

For example, with `step = 16`, the counter progresses as follows:

`16, 32, 48, 64, 80, 96...`

If the counter is updated every 10 minutes, it still performs one EEPROM update every 10 minutes.

With 15 slots and one update every 10 minutes, the theoretical lifetime is approximately 28.5 years, assuming 100,000 write cycles per cell and uniform wear distribution.

Actual endurance depends on the specific microcontroller, operating conditions, data retention requirements, and EEPROM write behavior.

# API reference

## Constructor

`Tiny Eeprom Counter(uint16_t startAddress, uint8_t slots = 15, uint8_t step = 16);`

Creates a counter instance.

- `startAddress`
    The starting byte address in EEPROM.
- `slots`
    The number of consecutive EEPROM cells in the ring buffer.
- `step`
    The stride between counter values. Must be a power of 2.

## Methods

- `bool begin()`
    Scans the allocated EEPROM and initializes internal state. Returns true if the parameters pass validation, false otherwise.
- `bool hasValue() const`
    Returns true if the ring buffer holds at least one valid sequence value.
- `uint8_t read() const`
    Returns the last value written.
- `bool write(uint8_t val)`
    Saves given value only if it's a multiple of `step`. Return true on success.
- `bool advance()`
    Increments the counter to the next step value

# Installation

Download or clone this repository into your Arduino `libraries/` directory:

```
cd ~/Arduino/libraries
git clone https://github.com/Kandul504/TinyEepromCounter.git
```

Then include the header in your project:

`#include <TinyEepromCounter.h>`

## License

MIT License. Free for open-source and commercial use.