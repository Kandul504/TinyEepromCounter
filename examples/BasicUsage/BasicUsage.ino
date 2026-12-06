#include <TinyEepromCounter.h>

// 15 slots, step 16. EEPROM addresses 0 to 14
TinyEepromCounter counter(0, 15, 16);

const uint8_t BUTTON_PIN = 2;
const uint8_t BATCH = 16;

uint8_t pressesInRam = 0;
bool lastState = HIGH;

void setup() {
    Serial.begin(9600);
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    if (!counter.begin()) {
        Serial.println(F("Invalid counter configuration"));
        while (true) { }
    }

    if (counter.hasValue()) {
        Serial.print(F("Last saved value: "));
        Serial.println(counter.read());
    } else {
        Serial.println(F("No saved value yet"));
    }
}

void loop() {
    bool state = digitalRead(BUTTON_PIN);

    // Detect a press
    if (lastState == HIGH && state == LOW) {
        pressesInRam++;
        Serial.print(F("Presses in RAM: "));
        Serial.println(pressesInRam);

        if (pressesInRam >= BATCH) {
            pressesInRam = 0;
            if (counter.advance()) { // true only when a write happened
                Serial.print(F("Saved. Value now: "));
                Serial.println(counter.read());
            }
        }
    }
    lastState = state;

    delay(20);
}