# Components

The parts used in the original build. The display is a ready-made board with the ESP32-S3 already inside: there is no separate microcontroller to buy or solder.

Read the [disclaimer](../DISCLAIMER.md) first. Use the photos and the model names as a reference when looking for the parts, and always compare the specifications.

## Main parts

| Photo | Part | Model | Purpose |
|---|---|---|---|
| <img src="images/parts/display.jpg" width="160" alt="Display with ESP32-S3"> | Display with ESP32-S3 | Guition **JC3248W535C**, capacitive touch | Runs the firmware, shows the dashboard |
| <img src="images/parts/relay-module.jpg" width="160" alt="Relay module"> | Relay module | **4 channels, 5 V coil**, optocouplers, selectable high/low level trigger | Switches the coil of the motor relay, the low beams and the beacon |
| <img src="images/parts/motor-relay.jpg" width="160" alt="Motor relay"> | Motor relay | WM686 type, **12 V coil, 200 A** contacts | Disconnects the motor |
| <img src="images/parts/ignition-key.jpg" width="160" alt="Ignition key"> | Ignition key | 16 mm key switch, **1NO+1NC, self-locking**, blue LED **3-6 V** | Turns the system on and off; its LED shows the status |
| <img src="images/parts/converter.svg" width="160" alt="Power converter"> | Power converter | **12 V to 5 V, 3 A (15 W)** step-down with wires, for example CPT C1205003 | Powers the display and the relay module |
| <img src="images/parts/battery.jpg" width="160" alt="Battery"> | Battery | Redodo 12.8 V 50 Ah LiFePO4 with Bluetooth BMS, 50 A maximum continuous current | Powers the vehicle, sends its data over Bluetooth |
| <img src="images/parts/main-fuse.jpg" width="160" alt="Main fuse"> | Main fuse | In-line holder for high current, next to the battery | Protects the main positive wire |
| <img src="images/parts/branch-fuse.jpg" width="160" alt="Branch fuses"> | Branch fuses | In-line blade fuse holders | Protect the wires of each load |
| <img src="images/parts/busbars.jpg" width="160" alt="Busbars"> | Busbars | One positive, one negative, with covers | Distribute the power to the loads |
| <img src="images/parts/terminal-block.jpg" width="160" alt="Terminal block"> | Terminal block | **9-pole pluggable**, 3.81 mm pitch, panel mount, socket and plug (15EDGKM type) | Connects the case to the vehicle wiring; unplugs to remove the case |
| <img src="images/parts/display-cables.jpg" width="160" alt="Display cables"> | Display cables | JST **1.25 mm** pitch, female, single head, 28 AWG, 150 mm: two **4-pin** and one **8-pin** | 4-pin into P1 for power, using only 2 wires (red +5 V, black GND); 8-pin into P2 (GPIO signals); 4-pin into P3 (GND) |
| <img src="images/parts/usb-cable.svg" width="160" alt="USB cable"> | USB cable | **USB-C** male to female extension, panel mount with two screws | Brings the USB port of the display to the outside of the case, for updates |
| <img src="images/case-view-1.png" width="160" alt="Case"> | Case | [3D-printable case](../hardware/case/cybergaucho-case.stl) | Holds the display, the terminal block and the USB port |

*The pictures of the display and of the terminal block are product photos of their sellers, shown for reference only and not covered by the license of this project.*

You also need a flyback diode and wires sized for the current of each load.

![Case open: the display on the left, the converter and the relay module inside](images/photo-case-inside.jpg)

## Power distribution and fuses

![Battery, main fuse, 200 A motor relay, branch fuse and busbars](images/photo-power-wiring.jpg)

> [!WARNING]
> A lithium battery can deliver a very high current into a short circuit, enough to start a fire. Do not rely on the BMS alone: install a **main fuse** and a **branch fuse for each load**.

```mermaid
flowchart LR
    BAT[Battery +] --> MF[Main fuse] --> BUS[Positive busbar]
    BUS --> F1[Motor fuse] --> MR[200 A motor relay] --> MOTOR[Motor]
    BUS --> F2[Control fuse] --> CONV[12 V to 5 V converter]
    BUS --> F3[Lights fuse] --> LIGHTS[Relay module contacts for the lights]
```

This is the recommended layout. All the loads return to the negative busbar, connected to the battery negative.

- **Main fuse:** on the positive wire, as close as possible to the battery terminal. The wire before the fuse is not protected: keep it short.
- **Branch fuses:** one for each load, where its wire leaves the busbar. If a light fails, the rest keeps working.
- **Fuse size:** a fuse protects the wire. Its rating must be higher than the normal current of the load, but never higher than the current the wire can carry safely.
- **Main fuse size:** also consider the limits of the battery. The one in this build is rated for 50 A continuous.
- **Control fuse:** the converter needs less than 2 A at 12 V, so a small fuse of 2 or 3 A is enough.
- **In the original build:** a 50 A main fuse protects everything, and a single 3 A fuse protects the display, the relay module and the lights together. It is simpler, but a fault in a light also turns off the display and opens the motor relay. Separate fuses, as in the diagram, are better: they need a separate 12 V feed for the COM contacts of the lights, because in the original build all of them share pole 8 of the [terminal block](wiring.md#terminal-block) with the converter. These values are an example: choose yours from your wires and loads.
- Use fuses and holders rated for DC and for at least 14.6 V.
- Cover the battery terminals and the busbars, and fix the battery and the cables so that they cannot move.
- Disconnect the battery, starting from the negative terminal, before working on the wiring.

## Display board

| Feature | Value |
|---|---|
| Microcontroller | ESP32-S3, 16 MB of flash, 8 MB of PSRAM |
| Display | 3.5" IPS, 320×480, AXS15231B controller |
| Touch | Capacitive |
| Supply | 5 V, about 150 mA, from USB-C or the 4-pin power connector (P1) |
| Module size | 94.5 × 62 mm |

### Connectors

From the manufacturer's manual and V1.0 schematic. Other revisions may differ: check the labels on your board.

| Connector | Type | Pins | Use in this project |
|---|---|---|---|
| **P1**, next to USB-C | JST 1.25 mm, 4-pin | 1 = **+5V**, 2 = TX, 3 = RX, 4 = **GND** | Power from the 5 V converter |
| **P2** | JST 1.25 mm, 8-pin | GPIO 5, 6, 7, 15, 16, 46, 9, 14 | Key, relays and status LED |
| **P3** | JST 1.25 mm, 4-pin | 1 = GND, 2 = 3.3 V, 3 = GPIO 17, 4 = GPIO 18 | Only GND, for the signals |
| **P5** | JST 1.25 mm, 2-pin | Battery + and - | **Not used** |
| **P6**, speaker | JST 1.25 mm, 2-pin | Amplifier output | Not used |

> [!WARNING]
> Do not power the board with 5 V through the 2-pin connector **P5**. It is the input for a single 3.7 V lithium cell (4.2 V at most) and is connected to the charging circuit. It also feeds GPIO 5, used for the ignition key, through a 33 kΩ / 100 kΩ divider: 5 V on P5 puts about 3.8 V on that pin when the key is off, more than the ESP32-S3 allows.

Because of that divider, always check that the display reacts to **both** key on and key off. If key off is not detected, move the key to a free pin such as GPIO 9 and change `PIN_KEY_IGNITION` in `config.h`.

![Back of the display: P1 with only red and black connected, P2 with the GPIO wires](images/photo-display-connectors.jpg)

*Only the +5V and GND wires of P1 are used. Unused wires are insulated with heat-shrink tubing.*

### Display cables

- Do not trust the wire colors: they may not match the pins. Follow the labels printed on the board, and check +5V and GND with a multimeter before plugging in the 4-pin cable. Reversed polarity can destroy the board.
- The colors of these ready-made cables are fixed and do not show the function of each wire. In the 8-pin cable of this build, the **black wire is GPIO 6 (motor relay), not ground**, and the red one is GPIO 5 (key), not +5 V.
- The wires are thin (28 AWG): use them only for the display and the signals. Power the relay module directly from the converter, not through the display.
- Insulate every unused wire: a loose end touching the relay module or another wire can cause a short circuit.
- The connectors are small and can come loose with vibration. Fix the cables inside the case.

Other 3.5" ESP32-S3 boards may use the same controller with different pins. They need changes in `src/display/esp_bsp.h`.

## Relay module

> [!CAUTION]
> Set the trigger jumpers to **high level** on every channel you use. The firmware switches a relay on with a high signal. With low level trigger the logic is reversed: **the motor could be enabled as soon as the system is powered**. Test it with the motor disconnected.

- The relays in this build are marked **SRD-05VDC-SL-C**, 10 A at 30 V DC.
- Buy the **5 V** version: the same module is also sold for 12 V and 24 V.
- The firmware uses three channels: motor relay coil (GPIO 6), low beams (GPIO 15) and beacon (GPIO 16). The fourth is a spare for future use: in this build it is wired to GPIO 7, which the firmware does not drive yet. Leave its contacts unconnected.
- The ESP32 outputs are 3.3 V. Check that they switch your module reliably.
- Use the **COM** and **NO** (normally open) contacts, so that a load is off when the relay is off.

![Relay module, converter and terminal block inside the case](images/photo-case-wiring.jpg)

## Motor relay

The small relays of the module must not carry the motor current: a motor draws much more than its normal current when it starts or stalls, and an overloaded contact can weld and leave the motor **permanently on**. In this build, the module only switches the 12 V coil of a 200 A automotive relay, and that relay disconnects the motor.

- Choose the **12 V coil** version. The same relay is also sold with a 24 V coil, and with a 100 A rating.
- Choose a coil rated for **continuous duty**. This relay stays on the whole time the vehicle is in use, and some versions are made only for short use, such as engine starting: they can overheat.
- Terminals 30 and 87 are the power contacts, 85 and 86 the coil. Check the diagram printed on the relay.
- Fit a flyback diode across the coil, with the cathode on the positive side, to protect the contacts of the relay module.
- Protect its wires with a fuse, see [Power distribution and fuses](#power-distribution-and-fuses).

## Ignition key

- Choose the **self-locking** version: it stays in position. The self-reset one springs back and would turn the system off.
- Use the **NO** (normally open) contact, between GPIO 5 and GND. The key only carries a signal, not the motor current.
- Its built-in blue LED is the status LED, driven by GPIO 14. Choose the **3-6 V** version: the 220 V one does not light up. Check that the LED has its own resistor and draws only a few milliamperes, or drive it through a transistor.

## Terminal block

- Buy the complete set: the panel socket stays on the case, the plug goes on the vehicle wiring.
- Its contacts are small. Use it for the key, the status LED, the 12 V supply, the lights and the coil of the motor relay, **never for the motor current**. Check that its current rating covers the lights.
- The order of the nine poles is in the [wiring guide](wiring.md#terminal-block). Label the wires before disconnecting anything.
- Tighten the two side screws of the plug, so that vibration does not pull it out.

## Case

The case is open to moisture and vibration on a vehicle used outdoors. Use stainless steel screws, since ordinary ones rust, and protect the inside from water.

## Power converter

- Typical wire colors: input red (+) and black (-), output yellow (+5 V) and black (-). Always follow the label of your converter: swapping input and output destroys it.
- Check that the input range printed on the converter covers the full battery range, including charging. A 12 V LiFePO4 battery can reach 14.6 V.
- Check the output with a multimeter **before** connecting the display: it must be 5 V.
- Put a branch fuse on the 12 V input.
- Connect the grounds of the converter, the display and the relay module together.
- Do not connect the converter and a USB cable at the same time, unless you have checked that your board allows it.

## Connections

See the [wiring guide](wiring.md) for the pins, the block diagram and the terminal block.
