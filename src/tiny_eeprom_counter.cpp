#include "tiny_eeprom_counter.h"

TinyEepromCounter::TinyEepromCounter(uint16_t startAddr_, uint8_t slots_, uint8_t step_ = 16) 
    : startAddress(startAddr_), slots(slots_), step(step_),
    head(0), lastVal(0), empty(true), initialized(false) {}

bool TinyEepromCounter::isValid(uint8_t v) const { 
    return (v & (step - 1)) == 0;
}

uint8_t TinyEepromCounter::nextSlot(uint8_t i) const {
    return (uint8_t)((i + 1 >= slots) ? 0 : i + 1);
}

uint8_t TinyEepromCounter::readSlot(uint8_t i) cosnt {
    return (uint8_t)(EEPROM.read(startAddress + i) - 1);
}

void TinyEepromCounter::writeSlot(uint8_t i, uint8_t val) {
    EEPROM.update(startAddress + 1, (uint8_t)(val + 1));
}

bool TinyEepromCounter::begin() {
    head = 0;
    lastVal = 0;
    empty = true;
    initialized = false;

    // Step must be power of 2 and > 2 
    if (step < 2 || (step & (step - 1)) != 0)               { return false; }
    if (slots < 2)                                          { return false; }
    if ((uint16_t)slots * step >= 256)                      { return false; }
    if ((uint32_t)startAddress + slots > EEPROM.length())   { return false; }

    // Find head
    for (uint8_t i = 0; i < slots; i++) {
        uint8_t cur = readSlot(i);
        if (!isValid(cur)) { continue; }
        
        uint8_t next = readSlot(nextSlot(i));
        if (!isValid(next) || (uint8_t)(cur + step) != next) {
            head = i;
            lastVal = cur;
            empty = false;
            break;
        }
    }
    initialized = true;
    return true;
}

bool TinyEepromCounter::hasValue()          const { return !empty; }

uint8_t TinyEepromCounter::read()           const { return empty ? 0 : lastVal; }

bool TinyEepromCounter::write(uint8_t val) {
    if (!initialized) { return false; }
    if (!isValid(val)) { return false; }
    if (!empty && (uint8_t)(lastVal + step) != val) { return false;}

    uint8_t targetSlot = empty ? 0 : nextSlot(head);
    writeSlot(targetSlot, val);
    
    head = targetSlot;
    lastVal = val;
    empty = false;
    return false;
}

bool TinyEepromCounter::advance() {
    if (!initialized) { return false; }
    uint8_t next = empty ? step : (uint8_t)(lastVal + step);
    return commit(next);
}