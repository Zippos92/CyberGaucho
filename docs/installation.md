# Installation

Read the [disclaimer](../DISCLAIMER.md) first.

## Requirements

| Item | Version |
|---|---|
| Arduino IDE | 2.x |
| **esp32** core by Espressif | Built with 3.3.8 |
| **lvgl** library | **8.4.0** (LVGL 9 is not compatible) |

## 1. Install the core and the library

1. In *Boards Manager*, install **esp32** by Espressif.
2. In *Library Manager*, search for **lvgl** and install version **8.4.0**.
3. Copy `firmware/lv_conf.h` to your Arduino `libraries` folder, **next to** the `lvgl` folder, not inside it:

```
Arduino/libraries/
  lvgl/
  lv_conf.h
```

## 2. Configure

In `firmware/CyberGaucho`, copy `config.example.h` to `config.h` and set:

- `BMS_MAC_ADDRESS`: the Bluetooth address of your battery. A generic Bluetooth scanner app such as nRF Connect can show it on Android.
- `DEFAULT_LANGUAGE`: the language used the first time you start the device.
- The pins and thresholds, if your wiring is different.

`config.h` is ignored by git, so your address is not published.

## 3. Build and upload

Open `firmware/CyberGaucho/CyberGaucho.ino` and select:

| Setting | Value |
|---|---|
| Board | ESP32S3 Dev Module |
| PSRAM | OPI PSRAM |
| Flash Size | 16MB |
| Partition Scheme | Huge APP |

## 4. Test on the bench

1. Leave the motor and the lights **disconnected**.
2. Tie **GPIO 5 to GND** to simulate the key. Without it the display stays off.
3. Check the startup screen, the four pages and the battery values.
4. Check the relay output in every situation listed in the [user guide](usage.md#motor-relay).

## Troubleshooting

| Problem | Likely cause |
|---|---|
| Display stays black | GPIO 5 is not tied to GND, or PSRAM is not set to OPI |
| Errors about `lv_disp_drv_t` | LVGL 9 is installed: install 8.4.0 |
| `lv_conf.h` not found | The file is not next to the `lvgl` folder |
| `config.h` not found | Copy `config.example.h` to `config.h` |
| Red X, no battery values | Wrong address, battery out of range, or the battery app is already connected |
