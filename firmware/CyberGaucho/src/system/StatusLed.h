#ifndef STATUS_LED_H
#define STATUS_LED_H

#include "../bms/BMSHandler.h"

/*
 * Status LED:
 *   double blink   BMS not connected
 *   slow breathing battery charging
 *   fast breathing battery discharging
 *   steady         battery idle
 */

// Fades the LED in and starts the task that drives it
void statusLedStart(BMSHandler* handler);

// Fades the LED out
void statusLedFadeOut();

#endif // STATUS_LED_H
