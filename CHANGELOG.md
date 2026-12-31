# Changelog

Versions follow the MAJOR.MINOR.PATCH scheme:

- **PATCH** (0.2.0 → 0.2.1): bug fixes only
- **MINOR** (0.2.0 → 0.3.0): new features
- **MAJOR** (0.x → 1.0.0): first stable release, then incompatible changes

## [0.3.0] - 2026-12-31

### Added
- History: minimum, average and maximum, plus the current value
- Dashboard: current, peak power since startup, MOSFET temperature, full capacity
- Screenshots and photos in the documentation

### Changed
- New look for every page, in the colors of the startup screen
- History shows one value at a time (power, current or voltage) over 5 minutes instead of 30 seconds, with labeled axes and automatic scale
- The page title and the BMS status are visible on every page
- Pages change instantly instead of sliding, which looked jerky on this display
- `config.h`: `CHART_VOLTAGE_MAX`, `CHART_CURRENT_MAX` and `CHART_POWER_MAX` are replaced by `BATTERY_VOLTAGE_MIN`, `BATTERY_VOLTAGE_MAX` and `POWER_BAR_MAX`

### Fixed
- Touches at the edge of the display could be reported one pixel outside it

## [0.2.0] - Not published

First version of the new code base. It merges the light controls and the battery history, which used to be two separate versions.

### Added
- Four pages: dashboard, lights, history, settings
- Display language, English or Italian, selected from the settings page and saved
- `config.h` file for pins, thresholds and BMS address
- Version number on the startup screen
- MIT license and disclaimer

### Changed
- The motor relay opens only after 3 seconds of continuous charging
- The motor relay closes only after real data has been received from the BMS
- History: one point per second, ±100 A and ±800 W scale, one fixed color per line
- Documentation, code comments and log messages are now in English
- Source files organized by topic under `src`

### Fixed
- Reconnection to the BMS after a disconnection, without a restart
- Possible crash while connecting to the BMS
- Short glitches on the ignition key wire no longer shut the system down
- A swipe that starts on a button no longer switches the lights
- Graphics accessed by several tasks at the same time
- SOC arc now resets when the BMS is not connected
- Typing effect of the subtitle on the startup screen

### Removed
- Unused `electric_car_image` and dead code
- Bundled copy of LVGL, now a dependency to install
