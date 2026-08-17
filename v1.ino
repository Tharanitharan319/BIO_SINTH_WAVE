const int PLANT_PIN = A0;
const int LED_PIN = 13;

// C Major Pentatonic Scale (Ambient Synth)
const uint8_t scale[] = {
  48, 50, 52, 55, 57, // C3, D3, E3, G3, A3
  60, 62, 64, 67, 69, // C4, D4, E4, G4, A4
  72, 74, 76, 79, 81  // C5, D5, E5, G5, A5
};
const uint8_t scale_len = sizeof(scale) / sizeof(scale[0]);

uint16_t dynamic_min = 300;
uint16_t dynamic_max = 700;
uint8_t  last_note = 0;

void sendMIDI(uint8_t status, uint8_t data1, uint8_t data2) {
    Serial.write(status);
    Serial.write(data1);
    Serial.write(data2);
}

void setup() {
    Serial.begin(31250);
    pinMode(LED_PIN, OUTPUT);
}

void loop() {
    // 1. Read Bio-Potential ADC Value
    uint16_t raw = analogRead(PLANT_PIN);

    // 2. Dynamic Auto-Calibration Window
    if (raw < dynamic_min) dynamic_min = raw;
    if (raw > dynamic_max) dynamic_max = raw;

    if (dynamic_max - dynamic_min > 40) {
        dynamic_min += 1;
        dynamic_max -= 1;
    } else {
        dynamic_max = dynamic_min + 40;
    }

    // 3. Map to Pentatonic Scale
    uint16_t clamped = constrain(raw, dynamic_min, dynamic_max);
    uint8_t idx = map(clamped, dynamic_min, dynamic_max, 0, scale_len - 1);
    uint8_t current_note = scale[idx];

    // 4. Transmit MIDI Note-On / Note-Off on Pitch Transition
    if (current_note != last_note) {
        if (last_note != 0) {
            sendMIDI(0x80, last_note, 0); // Note Off
        }
        sendMIDI(0x90, current_note, 100); // Note On
        last_note = current_note;
        digitalWrite(LED_PIN, !digitalRead(LED_PIN)); // Toggle Pin 13 LED
    }

    delay(100);
}