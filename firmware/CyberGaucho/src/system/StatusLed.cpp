#include "StatusLed.h"
#include "../../config.h"
#include "driver/ledc.h"

// Timer and channel 1 are used by the backlight (esp_bsp.c)
#define LED_TIMER   LEDC_TIMER_0
#define LED_CHANNEL LEDC_CHANNEL_0

#define FADE_STEP_MS        10
#define BLINK_STEP_MS       200
#define BREATH_SLOW_STEP_MS 15
#define BREATH_FAST_STEP_MS 5
#define BREATH_MIN          30

static BMSHandler* bms = nullptr;
static volatile bool fadeOut = false;

// level: 0-255
static void setLevel(int level) {
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LED_CHANNEL, level * 4095 / 255);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LED_CHANNEL);
}

static void ledTask(void* parameter) {
    int level = 0;
    int breathDir = 1;
    int blinkStep = 0;

    // Fade in
    while (level < 255 && !fadeOut) {
        setLevel(++level);
        vTaskDelay(pdMS_TO_TICKS(FADE_STEP_MS));
    }

    while (!fadeOut) {
        float current = bms->getCurrent();

        if (!bms->isReady()) {
            // Two blinks followed by a pause
            blinkStep = (blinkStep + 1) % 10;
            level = (blinkStep == 0 || blinkStep == 2) ? 255 : 0;
            setLevel(level);
            vTaskDelay(pdMS_TO_TICKS(BLINK_STEP_MS));
        } else if (current > CURRENT_THRESHOLD_A || current < -CURRENT_THRESHOLD_A) {
            level += breathDir;
            if (level >= 255) {
                level = 255;
                breathDir = -1;
            } else if (level <= BREATH_MIN) {
                level = BREATH_MIN;
                breathDir = 1;
            }
            setLevel(level);
            vTaskDelay(pdMS_TO_TICKS(current > 0 ? BREATH_SLOW_STEP_MS : BREATH_FAST_STEP_MS));
        } else {
            level = 255;
            setLevel(level);
            vTaskDelay(pdMS_TO_TICKS(50));
        }
    }

    // Fade out
    while (level > 0) {
        setLevel(--level);
        vTaskDelay(pdMS_TO_TICKS(FADE_STEP_MS));
    }
    vTaskDelete(NULL);
}

void statusLedStart(BMSHandler* handler) {
    bms = handler;

    ledc_timer_config_t timer = {};
    timer.speed_mode = LEDC_LOW_SPEED_MODE;
    timer.duty_resolution = LEDC_TIMER_12_BIT;
    timer.timer_num = LED_TIMER;
    timer.freq_hz = 5000;
    timer.clk_cfg = LEDC_AUTO_CLK;
    ledc_timer_config(&timer);

    ledc_channel_config_t channel = {};
    channel.gpio_num = PIN_STATUS_LED;
    channel.speed_mode = LEDC_LOW_SPEED_MODE;
    channel.channel = LED_CHANNEL;
    channel.timer_sel = LED_TIMER;
    ledc_channel_config(&channel);

    xTaskCreatePinnedToCore(ledTask, "LED Task", 3072, NULL, 2, NULL, 0);
}

void statusLedFadeOut() {
    fadeOut = true;
}
