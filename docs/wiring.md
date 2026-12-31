# Wiring

> [!WARNING]
> The GPIOs are 3.3 V logic signals. Never connect a relay coil, a lamp or the 12 V supply directly to them.

| GPIO | Name in `config.h` | Type | Connect to |
|---|---|---|---|
| 5 | `PIN_KEY_IGNITION` | Input with pull-up | Ignition key contact to GND (closed = on) |
| 6 | `PIN_MOTOR_RELAY` | Output, active high | Driver of the motor relay |
| 14 | `PIN_STATUS_LED` | PWM output | Status LED, through a resistor |
| 15 | `PIN_LOW_BEAM` | Output, active high | Driver of the low beams |
| 16 | `PIN_BEACON` | Output, active high | Driver of the beacon |

```mermaid
flowchart LR
    KEY[Ignition key] -->|GPIO 5| ESP[ESP32-S3 and display]
    BMS[Battery BMS] -.->|Bluetooth| ESP
    ESP -->|GPIO 6| MR[Relay driver] --> MOTOR[Motor relay]
    ESP -->|GPIO 14| LED[Status LED]
    ESP -->|GPIO 15| LB[Light driver] --> BEAMS[Low beams]
    ESP -->|GPIO 16| BD[Light driver] --> BEACON[Beacon with own flasher]
```

## Notes

- **Key:** wire a dry contact between GPIO 5 and GND. Do not feed the key's 12 V into the pin.
- **Beacon:** the output stays on while the beacon is enabled. The flashing must come from the beacon itself.
- **Relay drivers:** choose drivers that stay off when the input is floating, or add pull-down resistors. The GPIOs are not driven while the ESP32 starts.
- **Fuses:** protect each load with its own fuse.
- The display and the touch panel are wired inside the module. Their pins are in `src/display/esp_bsp.h`.
