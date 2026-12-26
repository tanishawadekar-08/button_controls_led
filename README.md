# Arduino Week 1

## Day 1: Button controls LED

An Arduino Uno (simulated in Wokwi) turns an LED on while a push button is held, and off when it is released.

### Wiring
- Pin 4 → 220 Ω resistor → LED → GND
- Pin 12 → push button → GND

### Code
```cpp
const int LED = 4;
const int BUTTON_PIN = 12;

void setup() {
  Serial.begin(9600);
  pinMode(LED, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
  bool pressed = digitalRead(BUTTON_PIN) == LOW;
  digitalWrite(LED, pressed);

  Serial.println(pressed ? "Pressed" : "Released");
  delay(100);
}
```

## What I learned

### `const int`
The pin number is fixed by the wiring. `const` makes the compiler reject code that tries to change it by mistake.

### `pinMode(pin, mode)`
C/C++ is case sensitive, so it must be spelled exactly `pinMode`. The Arduino core declares it as:

```cpp
void pinMode(uint8_t pin, uint8_t mode);
```

| Mode | Value on Uno | Meaning |
|---|---|---|
| `INPUT` | 0 | Pin reads a voltage |
| `OUTPUT` | 1 | Pin drives something |
| `INPUT_PULLUP` | 2 | Pin reads, and an internal resistor holds it `HIGH` until pulled `LOW` |

### `uint8_t`
An unsigned 8-bit integer (1 byte, 0 to 255). An `int` on the Uno is 2 bytes. When an `int` is converted to `uint8_t`, only the lower 8 bits are kept:

- 13 stays 13
- 255 stays 255
- 256 becomes 0
- 300 becomes 44

### `digitalWrite` and `digitalRead`
- `digitalWrite(pin, value)` sets an output pin `HIGH` or `LOW`.
- `digitalRead(pin)` tells whether a pin is `HIGH` or `LOW`.

### `Serial.begin(9600)`
Sets the speed of serial communication (not the speed of the microcontroller).

- 9600 baud here means 9600 bits per second.
- One frame = 1 start bit + 8 data bits + 1 stop bit = 10 bits.
- So 960 bytes per second, about 1.04 ms per byte (104 µs per bit).
- Sending `HELLO` (5 characters) takes about 5.2 ms.

### `? :`
A short form of `if else`: it prints `Pressed` when `pressed` is true, otherwise `Released`.

## Bugs I fixed
- LED stayed off: wires were one breadboard column off.
- LED stayed on: the breadboard joined the button's legs, so pin 12 was always `LOW`.
