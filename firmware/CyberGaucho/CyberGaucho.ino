/*
 * CyberGaucho - dashboard for a small electric vehicle with a LiFePO4 battery
 * (Redodo, LiTime or compatible Bluetooth BMS). Educational project.
 *
 * Copyright (c) 2025-2026 Zippos92
 * SPDX-License-Identifier: MIT
 *
 * WARNING: this software drives the motor relay of a vehicle. It is not a
 * certified safety device. Use at your own risk: read DISCLAIMER.md first.
 *
 * Who does what:
 *   - LVGL task (lv_port.c)  all graphics and touch
 *   - bmsTask (core 0)       Bluetooth link to the BMS (blocking operations)
 *   - LED task (core 0)      status LED
 *   - loop() (core 1)        ignition key and motor relay
 */
#include <Arduino.h>
#include <lvgl.h>
#include "config.h"
#include "version.h"
#include "src/display/display.h"
#include "src/display/esp_bsp.h"
#include "src/display/lv_port.h"
#include "src/bms/BMSHandler.h"
#include "src/ui/UI.h"
#include "src/ui/ShutdownScreen.h"
#include "src/ui/Language.h"
#include "src/system/StatusLed.h"

BMSHandler bmsHandler;
UI ui;
ShutdownScreen shutdownScreen;

volatile bool systemActive = false;
volatile bool isShuttingDown = false;

// ---------------------------------------------------------------------------
// Bluetooth
// ---------------------------------------------------------------------------
void bmsTask(void* parameter) {
    bmsHandler.connect();

    while (!isShuttingDown) {
        bmsHandler.update();  // Reads the data and reconnects if needed
        vTaskDelay(pdMS_TO_TICKS(10));
    }

    bmsHandler.disconnect();
    vTaskDelete(NULL);
}

// ---------------------------------------------------------------------------
// Startup and shutdown
// ---------------------------------------------------------------------------
void startSystem() {
    Serial.println("Key on: starting");
    systemActive = true;

    bsp_display_backlight_on();
    bsp_display_lock(0);
    ui.init(&bmsHandler);
    bsp_display_unlock();

    statusLedStart(&bmsHandler);
    xTaskCreatePinnedToCore(bmsTask, "BMS Task", 10000, NULL, 1, NULL, 0);
}

void beginShutdown() {
    Serial.println("Key off: shutting down");
    isShuttingDown = true;
    statusLedFadeOut();

    bsp_display_lock(0);
    shutdownScreen.init();
    bsp_display_unlock();
}

// Called by the LVGL task when the shutdown screen ends
void onShutdownComplete(void* userData) {
    bsp_display_backlight_off();
    digitalWrite(PIN_MOTOR_RELAY, LOW);
    digitalWrite(PIN_LOW_BEAM, LOW);
    digitalWrite(PIN_BEACON, LOW);

    Serial.println("Restarting, waiting for the key");
    Serial.flush();
    delay(200);
    ESP.restart();
}

// Filtered key state: a change only counts if it stays stable
bool isKeyOn() {
    static bool stableState = false;
    static bool lastReading = false;
    static unsigned long lastChange = 0;

    bool reading = (digitalRead(PIN_KEY_IGNITION) == LOW);  // Active low
    if (reading != lastReading) {
        lastReading = reading;
        lastChange = millis();
    }
    if (millis() - lastChange >= KEY_DEBOUNCE_MS) {
        stableState = reading;
    }
    return stableState;
}

// ---------------------------------------------------------------------------
// Motor relay
// ---------------------------------------------------------------------------
// - Without BMS data the state does not change: at startup the motor stays off,
//   and if the connection drops while driving it stays on.
// - While charging the motor is disabled, but only after CHARGE_CONFIRM_MS.
void updateMotorRelay() {
    static bool charging = false;
    static unsigned long chargingSince = 0;

    if (!bmsHandler.isReady()) {
        charging = false;
        return;
    }

    if (bmsHandler.getCurrent() > CURRENT_THRESHOLD_A) {
        if (!charging) {
            charging = true;
            chargingSince = millis();
        }
        if (millis() - chargingSince >= CHARGE_CONFIRM_MS) {
            digitalWrite(PIN_MOTOR_RELAY, LOW);
        }
    } else {
        charging = false;
        digitalWrite(PIN_MOTOR_RELAY, HIGH);
    }
}

// ---------------------------------------------------------------------------
void setup() {
    // Outputs first, in a safe state
    pinMode(PIN_MOTOR_RELAY, OUTPUT);
    pinMode(PIN_LOW_BEAM, OUTPUT);
    pinMode(PIN_BEACON, OUTPUT);
    digitalWrite(PIN_MOTOR_RELAY, LOW);
    digitalWrite(PIN_LOW_BEAM, LOW);
    digitalWrite(PIN_BEACON, LOW);
    pinMode(PIN_KEY_IGNITION, INPUT_PULLUP);

    Serial.begin(115200);
    Serial.println("CyberGaucho v" FIRMWARE_VERSION);

    languageLoad();
    bmsHandler.init(BMS_MAC_ADDRESS);

    bsp_display_cfg_t cfg = {
        .lvgl_port_cfg = ESP_LVGL_PORT_INIT_CONFIG(),
        .buffer_size = EXAMPLE_LCD_QSPI_H_RES * EXAMPLE_LCD_QSPI_V_RES,
        .rotate = LV_DISP_ROT_90,
    };
    // All graphics run in the LVGL task: it needs more than the default
    // 4096 bytes of stack, and a short maximum sleep for smooth animations
    cfg.lvgl_port_cfg.task_stack = 8192;
    cfg.lvgl_port_cfg.task_max_sleep_ms = 10;

    bsp_display_start_with_config(&cfg);
    bsp_display_backlight_off();  // Turned on by the key

    shutdownScreen.setOnCompletedCallback(onShutdownComplete, NULL);
}

void loop() {
    bool keyOn = isKeyOn();

    if (keyOn && !systemActive) {
        startSystem();
    } else if (!keyOn && systemActive && !isShuttingDown) {
        beginShutdown();
    }

    if (systemActive && !isShuttingDown) {
        updateMotorRelay();
    }

    delay(10);
}
