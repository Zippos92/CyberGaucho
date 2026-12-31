# User guide

## Pages

Swipe left or right to change page.

| Page | Content |
|---|---|
| Dashboard | SOC and charge status, voltage and current, power and peak power since startup, battery and MOSFET temperature, remaining and full capacity |
| Lights | Low beams (green when on) and beacon (amber when on) |
| History | Last 5 minutes of power, current or voltage: tap a name to select it. Each point is the average of 3 seconds. Power and current are positive when charging, negative when discharging. The history is cleared at power off |
| Settings | Display language and firmware version |

The top right corner shows the BMS connection on every page: green when connected, red when not.

![Dashboard page](images/screen-dashboard.png)

![History page](images/screen-history.png)

## Changing the language

Open the **Settings** page and tap **English** or **Italiano**. The change is immediate and is kept after power off.

## Turning on and off

- **Key on:** the startup screen appears, then the dashboard. The vehicle does not start until the BMS is connected.
- **Key off:** the shutdown screen appears. The motor relay, the lights and the display switch off about 3 seconds later.

![Startup screen](images/screen-splash.png)

## Motor relay

| Situation | Relay |
|---|---|
| Startup, BMS not connected yet | Off |
| BMS connected, battery discharging or idle | On |
| Charging for more than 3 seconds | Off |
| Bluetooth connection lost | Keeps its last state |

## Status LED

| LED | Meaning |
|---|---|
| Double blink | BMS not connected |
| Slow breathing | Charging |
| Fast breathing | Discharging |
| Steady | Idle |
