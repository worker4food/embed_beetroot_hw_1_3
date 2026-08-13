#include <Arduino.h>

#define BAUD_RATE 115200

// Blue+Red+Blue (BRB)
//
//         +-- [A(+) Blue LED K(-)] --+
// pin7 ---+                          +-- [ 220 Ohm ] -- GND
//         +-- [A(+) Blue LED K(-)] --+
//         |
//         +-- [K(-) Red LED  A(+)] ----- [ 220 Ohm ] -- +3.3V

// 3 white LEDs (Trio)
//
// pin09 --+-- [A(+) Blue LED K(-)] -- [ 220 Ohm ] -- GND
// pin10 --+-- [A(+) Blue LED K(-)] -- [ 220 Ohm ] -- GND
// pin11 --+-- [A(+) Blue LED K(-)] -- [ 220 Ohm ] -- GND

constexpr auto BRBLedsPin = 7u;
static auto BRBState = HIGH;

constexpr auto TrioLeftPin = 9u;
constexpr auto TrioUpPin = 10u;
constexpr auto TrioRightPin = 11u;

struct TrioState {
    int leftLevel;
    int upLevel;
    int rightLevel;
    long durationMs;
};

constexpr TrioState TrioSeq[] = {
    {HIGH, LOW,  LOW,  50},
    {LOW,  LOW,  LOW,  50},
    {HIGH, LOW,  LOW,  50},
    {LOW,  LOW,  LOW,  50},
    {HIGH, LOW,  LOW,  50},
    {LOW,  LOW,  LOW,  100},

    {LOW,  LOW,  HIGH, 50},
    {LOW,  LOW,  LOW,  50},
    {LOW,  LOW,  HIGH, 50},
    {LOW,  LOW,  LOW,  50},
    {LOW,  LOW,  HIGH, 50},
    {LOW,  LOW,  LOW,  100},

    {LOW,  HIGH, LOW,  40},
    {LOW,  LOW,  LOW,  40},
    {LOW,  HIGH, LOW,  40},
    {LOW,  LOW,  LOW,  150},

    {HIGH, LOW,  LOW,  80},
    {LOW,  HIGH, LOW,  80},
    {LOW,  LOW,  HIGH, 80},
    {LOW,  LOW,  LOW,  150},

    {HIGH, HIGH, HIGH, 50},
    {LOW,  LOW,  LOW,  50},
    {HIGH, HIGH, HIGH, 50},
    {LOW,  LOW,  LOW,  150},

    {LOW,  HIGH, LOW,  100},
    {HIGH, LOW,  HIGH, 100},
    {LOW,  LOW,  LOW,  300}
};
constexpr int SeqLength = sizeof(TrioSeq) / sizeof(TrioSeq[0]);

unsigned long lastSeqUpdate = 0;
int currentStep = 0;

unsigned long lastBRBUpdate = 0;
constexpr auto BRBInterval = 150;

void blinkBRB() {
    BRBState = (BRBState == LOW) ? HIGH : LOW;
    digitalWrite(BRBLedsPin, BRBState);
}

void blinkTrio(const TrioState& state) {

    digitalWrite(TrioLeftPin,  state.leftLevel);
    digitalWrite(TrioUpPin,    state.upLevel);
    digitalWrite(TrioRightPin, state.rightLevel);

    currentStep = (currentStep + 1) % SeqLength;
}

void setup() {
    Serial.begin(BAUD_RATE);

    pinMode(BRBLedsPin, OUTPUT);

    pinMode(TrioLeftPin, OUTPUT);
    pinMode(TrioUpPin, OUTPUT);
    pinMode(TrioRightPin, OUTPUT);

    Serial.println("Pin config: ");
    Serial.printf("BRBLedsPin: %u\n", BRBLedsPin);
    Serial.printf("TrioLeftPin: %u\n", TrioLeftPin);
    Serial.printf("TrioUpPin: %u\n", TrioUpPin);
    Serial.printf("TrioRightPin: %u\n", TrioRightPin);
}

void loop() {
    auto currentMillis = millis();

    if (currentMillis - lastBRBUpdate >= BRBInterval) {
        lastBRBUpdate = currentMillis;
        blinkBRB();
    }

    auto trioState = TrioSeq[currentStep];
    if (currentMillis - lastSeqUpdate >= trioState.durationMs) {
        lastSeqUpdate = currentMillis;
        blinkTrio(trioState);
    }
}
