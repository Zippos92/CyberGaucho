# CyberGaucho

Touchscreen dashboard for a small electric vehicle with a Redodo or LiTime LiFePO4 battery. It reads the battery over Bluetooth and handles the ignition key, the motor relay and the lights.

It was created for educational purposes only, on a modified Peg Perego Gaucho ride-on vehicle.

> [!WARNING]
> This project drives the motor relay of a vehicle. It is an educational project, not a certified safety device, and you use it entirely at your own risk. Read the [DISCLAIMER](DISCLAIMER.md) before building or installing it.

| | |
|---|---|
| ![Dashboard page](docs/images/screen-dashboard.png) | ![History page](docs/images/screen-history.png) |
| ![Lights page](docs/images/screen-lights.png) | ![Settings page](docs/images/screen-settings.png) |

*Rendered from the firmware's interface code with simulated battery data.*

## On the vehicle

![Dashboard mounted on the vehicle, battery charging](docs/images/photo-dashboard.jpg)

| | |
|---|---|
| ![Voltage history while charging](docs/images/photo-history.jpg) | ![Low beams and beacon switched on](docs/images/photo-lights.jpg) |

*Display set to Italian, battery charging.*

## Features

- **Dashboard:** state of charge (SOC), voltage, power, temperature, capacity, charge status
- **Lights:** low beams and beacon
- **History:** power, current or voltage over the last 5 minutes, with minimum, average and maximum
- **Settings:** English or Italian display
- **Ignition key** with startup and shutdown screens
- **Motor relay**, disabled while charging
- **Status LED**

## Hardware

- ESP32-S3 with 16 MB of flash and 8 MB of OPI PSRAM
- 320×480 touch display with AXS15231B controller (QSPI)
- 12 V LiFePO4 battery with a compatible Bluetooth BMS, see below
- Relay module for the lights and the motor relay
- 12 V automotive relay for the motor
- Key switch with built-in LED
- [3D-printable case](hardware/case/cybergaucho-case.stl)

| | |
|---|---|
| ![3D model of the case, first view](docs/images/case-view-1.png) | ![3D model of the case, second view](docs/images/case-view-2.png) |

### Compatible batteries

| Battery | Status |
|---|---|
| Redodo 12 V with Bluetooth | Tested, used on the vehicle |
| LiTime 12 V with Bluetooth | Same Bluetooth protocol, not tested with this project |
| Other brands using the same protocol | May work, not tested |

## Quick start

1. Install the **esp32** core and **lvgl 8.4.0** in the Arduino IDE.
2. Copy `firmware/lv_conf.h` next to the `lvgl` library folder.
3. Copy `config.example.h` to `config.h` and enter the Bluetooth address of your battery.
4. Open `firmware/CyberGaucho/CyberGaucho.ino`, select the board settings, build and upload.

The [installation guide](docs/installation.md) has every step, including the board settings and the bench test.

## Documentation

| Guide | Content |
|---|---|
| [Installation](docs/installation.md) | Requirements, configuration, upload, troubleshooting |
| [Components](docs/components.md) | Parts used in the build and what to check before buying |
| [Wiring](docs/wiring.md) | Pins and connections |
| [User guide](docs/usage.md) | Pages, language, relay and LED behavior |
| [Development](docs/development.md) | Code structure, adding languages and pages, releases |
| [Changelog](CHANGELOG.md) | Changes in each version |

## Repository layout

```
docs/        guides and images
firmware/    Arduino sketch and LVGL configuration
hardware/    3D-printable case
```

## Support

If you find this project useful, you can [buy me a coffee on Ko-fi](https://ko-fi.com/zippos92).

## License

Released under the [MIT License](LICENSE), copyright (c) 2025-2026 Zippos92.

Third-party code keeps its own license:

- `src/bms/BMSClient`: based on [Litime_BMS_ESP32](https://github.com/mirosieber/Litime_BMS_ESP32) by Miro Sieber, MIT, modified
- `src/display`: display and touch drivers by Espressif Systems, Apache 2.0 or CC0 as stated in each file, partly modified
- [LVGL](https://lvgl.io): MIT, installed separately

## Trademarks

Peg Perego, Gaucho, Redodo, LiTime, Espressif and all other names mentioned are trademarks of their respective owners, used here only to describe the project and its compatibility. This project is independent: it is not affiliated with, endorsed by or sponsored by any of them.
