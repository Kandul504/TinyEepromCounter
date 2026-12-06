#pragma once
#include <Arduino.h>
#include <EEPROM.h>
#include <stdint.h>

class TinyEepromCounter {
private:
    uint16_t startAddress;
    uint8_t slots;
    uint8_t step;
    uint8_t head;       // Index of last saved slot
    uint8_t lastVal;    // Last saved value
    bool empty;         // Signals if ring has valid writes
    bool initialized;

    // Checks is v is a multiple of step
    bool isValid(uint8_t v) const;

    // Returns next slot address
    uint8_t nextSlot(uint8_t i) const;

    // Return value under startAddress + i
    uint8_t readSlot(uint8_t i) const;

    // Writes val under startAddress + i
    void writeSlot(uint8_t i, uint8_t val);

public:
    // Addresses will grow from startAddr_ to startAddr_ + slots
    TinyEepromCounter(uint16_t startAddr_, uint8_t slots_ = 15, uint8_t step_ = 16);

    // Searches slots for breaks, so that mem[i] + step != mem[i + 1]
    // Sets internal storage variables after reset
    bool begin();

    // Returns true if memory has at least 1 slot filled
    bool hasValue() const;

    // Returns last written value
    uint8_t read() const;
    
    // Saves given value
    // Saves only if value is multiple of `step` and is different than the last write
    bool write(uint8_t val);    

    // Increments counter to next step value 
    bool advance();
};