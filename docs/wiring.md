# Wiring

The parts are listed in the [components guide](components.md).

> [!WARNING]
> The GPIOs are 3.3 V logic signals. Never connect a relay coil, a lamp or the 12 V supply directly to them.

| GPIO | Name in `config.h` | Type | Connect to |
|---|---|---|---|
| 5 | `PIN_KEY_IGNITION` | Input with pull-up | Ignition key contact to GND (closed = on) |
| 6 | `PIN_MOTOR_RELAY` | Output, active high | Driver of the motor relay |
| 7 | - | Not used by the firmware | Spare relay channel (optional) |
| 14 | `PIN_STATUS_LED` | PWM output | Status LED (in this build, the 3-6 V LED of the key), through a resistor if it has none |
| 15 | `PIN_LOW_BEAM` | Output, active high | Driver of the low beams |
| 16 | `PIN_BEACON` | Output, active high | Driver of the beacon |

## Power

```mermaid
flowchart TB
    BAT["Battery +"] --> MF["Main fuse"] --> BUS["Positive busbar"] --> SF["Services fuse"] --> P8(["Pole 8: +12 V"])
    P8 --> CONV["12 V to 5 V converter"]
    P8 --> COM["COM of the 4 relays"]
    CONV -->|"5 V"| ESP["Display, connector P1"]
    CONV -->|"5 V"| RM["Relay module supply"]
```

The negative goes from the battery to the negative busbar, then to pole 9 and the converter. The negative wires of the motor relay coil, the low beams and the beacon return directly to the negative busbar and do not pass through the case.

The motor circuit is in [Power distribution and fuses](components.md#power-distribution-and-fuses).

## Key, LED and battery data

```mermaid
flowchart LR
    KEY["Ignition key"] --> P2(["Pole 2"]) -->|"GPIO 5"| ESP["Display"]
    BMS["Battery BMS"] -.->|"Bluetooth"| ESP
    ESP -->|"GPIO 14"| P1(["Pole 1"]) --> LED["Key LED"]
```

The other side of the key contact and the negative of the LED go to pole 3 (GND).

## Outputs

```mermaid
flowchart LR
    ESP["Display"] -->|"GPIO 16"| R1["Relay 1"] --> P4(["Pole 4"]) --> BEACON["Beacon"]
    ESP -->|"GPIO 15"| R2["Relay 2"] --> P5(["Pole 5"]) --> BEAMS["Low beams"]
    ESP -.->|"GPIO 7"| R3["Relay 3"] -.-> P6(["Pole 6"]) -.-> SPARE["Spare"]
    ESP -->|"GPIO 6"| R4["Relay 4"] --> P7(["Pole 7"]) --> COIL["Motor relay coil"]
```

## Terminal block

The 9 poles, in order, as wired in the original build:

| Pole | Signal | Inside the case | Outside the case |
|---|---|---|---|
| 1 | Status LED | GPIO 14 | Positive of the key LED |
| 2 | Ignition | GPIO 5 | NO contact of the key |
| 3 | GND | Signal ground | Other side of the key contact and negative of the LED |
| 4 | Beacon | NO of relay 1 (GPIO 16) | Beacon + |
| 5 | Low beams | NO of relay 2 (GPIO 15) | Low beams + |
| 6 | Spare | NO of relay 3 (GPIO 7) | Spare, not connected |
| 7 | Motor relay | NO of relay 4 (GPIO 6) | Motor relay coil + |
| 8 | +12 V in | COM of all four relays and converter input + | Positive busbar, through the services fuse |
| 9 | Battery negative | Converter input - | Negative busbar |

> [!WARNING]
> Pole 8 is always live while the battery is connected, and poles 4 to 7 carry 12 V when their relay is on. Never swap them with poles 1 and 2: they go straight to the ESP32 pins, and 12 V destroys the board.

- Connect each GPIO to the matching input of the module: GPIO 16 to IN1, GPIO 15 to IN2, GPIO 7 to IN3 and GPIO 6 to IN4. Test every output with the motor disconnected before the first drive.
- Pole 8 carries the current of the converter and of all the loads together. Size its wire and fuse for the total, and stay within the rating of the terminal block.

## Notes

- **Key:** wire a dry contact between GPIO 5 and GND. Do not feed the key's 12 V into the pin.
- **Display power:** connect 5 V to the 4-pin connector P1, not to the 2-pin battery connector P5. See [Connectors](components.md#connectors).
- **Beacon:** the output stays on while the beacon is enabled. The flashing must come from the beacon itself.
- **Relay drivers:** choose drivers that stay off when the input is floating, or add pull-down resistors. The GPIOs are not driven while the ESP32 starts.
- **Fuses:** install a main fuse next to the battery and a branch fuse for each load. See [Power distribution and fuses](components.md#power-distribution-and-fuses).
- The display and the touch panel are wired inside the module. Their pins are in `src/display/esp_bsp.h`.
