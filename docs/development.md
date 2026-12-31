# Development

## Source code

```
firmware/CyberGaucho/
  CyberGaucho.ino       startup, ignition key, motor relay
  config.example.h      template for config.h: pins, thresholds, BMS address
  version.h             firmware version
  src/
    bms/
      BMSClient         Bluetooth protocol of Redodo and LiTime batteries
      BMSHandler        battery data and reconnection
    ui/
      UI                dashboard, lights, history and settings pages
      HistoryChart      history data and chart drawing
      Theme             colors, cards, bars and icons
      SplashScreen      startup screen
      ShutdownScreen    shutdown screen
      Language          texts and language selection
    system/
      StatusLed         status LED
    display/            Espressif display and touch drivers
```

## Tasks

| Task | Core | Job |
|---|---|---|
| LVGL task | Any | All graphics and touch |
| `bmsTask` | 0 | Bluetooth link to the BMS. Connecting can block for up to 30 seconds |
| LED task | 0 | Status LED |
| `loop()` | 1 | Ignition key and motor relay |

**Graphics rule:** only the LVGL task calls LVGL. Code in any other task must hold the lock:

```cpp
bsp_display_lock(0);
// LVGL calls
bsp_display_unlock();
```

Do not call `lv_task_handler()`: the LVGL task already does.

## Adding a language

1. In `src/ui/Language.h`, add an entry to `enum Language`, before `LANG_COUNT`.
2. In `src/ui/Language.cpp`, add its texts to `STRINGS`, in the same order as the enum.

The settings page creates one button per language. The buttons sit on a single row, which fits two. For more, adjust the layout in `UI::createSettingsPage()`. The built-in fonts only include ASCII and the degree sign.

## Adding a page

1. In `src/ui/UI.h`, add an entry to `enum Page`, before `PAGE_COUNT`.
2. Write its `create...Page()` function and call it from `UI::createUI()`.
3. Add its title to `UI::updateHeader()`.

Swiping and page dots adapt automatically.

## Releasing a version

1. Update `FIRMWARE_VERSION` in `version.h`.
2. Add the changes to [CHANGELOG.md](../CHANGELOG.md).
3. Test on the bench, then create a git tag, for example `v0.3.0`, and a GitHub release.
