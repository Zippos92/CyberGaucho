#include "UI.h"
#include "../../config.h"
#include "../../version.h"
#include "SplashScreen.h"

struct MetricInfo {
    const char* Strings::*name;
    const char* unit;
    int decimals;
    uint32_t color;
};

// Same order as the Metric enum
static const MetricInfo METRICS[METRIC_COUNT] = {
    {&Strings::power, "W", 0, COLOR_AMBER},
    {&Strings::current, "A", 1, COLOR_GREEN},
    {&Strings::voltage, "V", 2, COLOR_BLUE},
};

static void makeClickable(lv_obj_t* obj, lv_event_cb_t callback, void* userData) {
    lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(obj, lv_color_hex(COLOR_BORDER), LV_STATE_PRESSED);
    lv_obj_add_event_cb(obj, callback, LV_EVENT_CLICKED, userData);
}

// Highlights the border of a selected or active card
static void setHighlight(lv_obj_t* card, bool active, uint32_t color) {
    lv_obj_set_style_border_color(card, lv_color_hex(active ? color : COLOR_BORDER), 0);
    lv_obj_set_style_border_width(card, 2, 0);  // Fixed width, so the content does not move
}

// ---------------------------------------------------------------------------
// Interface creation
// ---------------------------------------------------------------------------

void UI::init(BMSHandler* handler) {
    bmsHandler = handler;

    SplashScreen* splash = new SplashScreen();
    splash->setOnCompletedCallback(onSplashScreenCompleted, this);
    splash->init();
}

void UI::onSplashScreenCompleted(void* userData) {
    ((UI*)userData)->createUI();
}

void UI::createUI() {
    mainScreen = lv_obj_create(NULL);
    lv_obj_clear_flag(mainScreen, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(mainScreen, lv_color_hex(COLOR_BACKGROUND), 0);
    lv_obj_add_event_cb(mainScreen, onGesture, LV_EVENT_GESTURE, this);
    lv_scr_load(mainScreen);

    // Only the current page is visible
    for (int i = 0; i < PAGE_COUNT; i++) {
        pages[i] = lv_obj_create(mainScreen);
        lv_obj_remove_style_all(pages[i]);
        lv_obj_set_size(pages[i], LV_HOR_RES, LV_VER_RES);
        if (i != currentPage) lv_obj_add_flag(pages[i], LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_flag(pages[i], LV_OBJ_FLAG_SCROLLABLE);
    }

    createHeader();
    createHomePage();
    createLightsPage();
    createHistoryPage();
    createSettingsPage();
    createPageDots();

    updateHeader();
    updateValues();
    updateHistory();
    lv_timer_create(onUpdateTimer, 1000, this);
}

// Title and BMS status, visible on every page
void UI::createHeader() {
    pageTitle = themeLabel(mainScreen, &lv_font_montserrat_18, COLOR_CYAN);
    lv_obj_align(pageTitle, LV_ALIGN_TOP_LEFT, PAGE_MARGIN + 2, 9);

    connectionStatus = themeLabel(mainScreen, &lv_font_montserrat_14, COLOR_RED);
    lv_obj_align(connectionStatus, LV_ALIGN_TOP_RIGHT, -(PAGE_MARGIN + 2), 11);
}

void UI::createPageDots() {
    for (int i = 0; i < PAGE_COUNT; i++) {
        pageDots[i] = lv_obj_create(mainScreen);
        lv_obj_remove_style_all(pageDots[i]);
        lv_obj_set_size(pageDots[i], 18, 4);
        lv_obj_align(pageDots[i], LV_ALIGN_BOTTOM_MID, (2 * i - (PAGE_COUNT - 1)) * 12, -9);
        lv_obj_set_style_radius(pageDots[i], LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_opa(pageDots[i], LV_OPA_COVER, 0);
    }
}

UI::ValueCard UI::createValueCard(int x, int y, const char* Strings::*title, uint32_t color) {
    const int width = 124;
    lv_obj_t* card = themeCard(pages[PAGE_HOME], x, y, width, 122);

    lv_obj_t* titleLabel = themeLabel(card, &lv_font_montserrat_14, COLOR_MUTED);
    addText(titleLabel, title);
    lv_obj_set_pos(titleLabel, 12, 11);

    ValueCard result;
    result.value = themeLabel(card, &lv_font_montserrat_26, COLOR_TEXT);
    lv_obj_set_pos(result.value, 12, 34);
    result.bar = themeBar(card, width - 24, color);
    lv_obj_set_pos(result.bar, 12, 74);
    result.caption = themeLabel(card, &lv_font_montserrat_14, COLOR_MUTED);
    lv_obj_set_pos(result.caption, 12, 90);
    return result;
}

void UI::createHomePage() {
    const int rightX = LV_HOR_RES - PAGE_MARGIN - 124;
    const int row1 = HEADER_HEIGHT + 2;
    const int row2 = row1 + 128;

    voltageCard = createValueCard(PAGE_MARGIN, row1, &Strings::voltage, COLOR_BLUE);
    powerCard = createValueCard(PAGE_MARGIN, row2, &Strings::power, COLOR_AMBER);
    temperatureCard = createValueCard(rightX, row1, &Strings::temperature, COLOR_RED);
    capacityCard = createValueCard(rightX, row2, &Strings::capacity, COLOR_GREEN);

    // State of charge gauge in the center
    socArc = lv_arc_create(pages[PAGE_HOME]);
    lv_obj_set_size(socArc, 200, 200);
    lv_obj_align(socArc, LV_ALIGN_TOP_MID, 0, row1 + 29);
    lv_arc_set_rotation(socArc, 135);
    lv_arc_set_bg_angles(socArc, 0, 270);
    lv_arc_set_range(socArc, 0, 100);
    lv_arc_set_value(socArc, 0);
    lv_obj_remove_style(socArc, NULL, LV_PART_KNOB);
    lv_obj_clear_flag(socArc, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_width(socArc, 16, LV_PART_MAIN);
    lv_obj_set_style_arc_color(socArc, lv_color_hex(COLOR_TRACK), LV_PART_MAIN);
    lv_obj_set_style_arc_width(socArc, 16, LV_PART_INDICATOR);

    lv_obj_t* title = themeLabel(socArc, &lv_font_montserrat_16, COLOR_MUTED);
    lv_label_set_text(title, "SOC");
    lv_obj_align(title, LV_ALIGN_CENTER, 0, -42);

    socLabel = themeLabel(socArc, &lv_font_montserrat_48, COLOR_TEXT);
    lv_obj_align(socLabel, LV_ALIGN_CENTER, 0, 0);

    statusLabel = themeLabel(socArc, &lv_font_montserrat_14, COLOR_MUTED);
    lv_obj_align(statusLabel, LV_ALIGN_CENTER, 0, 42);
}

// ---------------------------------------------------------------------------
// Battery data
// ---------------------------------------------------------------------------

void UI::updateHeader() {
    bool ready = bmsHandler->isReady();
    lv_label_set_text(connectionStatus, ready ? LV_SYMBOL_BLUETOOTH "  BMS" : LV_SYMBOL_CLOSE "  BMS");
    lv_obj_set_style_text_color(connectionStatus, lv_color_hex(ready ? COLOR_GREEN : COLOR_RED), 0);

    const char* titles[PAGE_COUNT] = {"CYBER GAUCHO", tr().lightsTitle, tr().historyTitle, tr().settingsTitle};
    lv_label_set_text(pageTitle, titles[currentPage]);

    for (int i = 0; i < PAGE_COUNT; i++) {
        lv_obj_set_style_bg_color(pageDots[i], lv_color_hex(i == currentPage ? COLOR_CYAN : COLOR_BORDER), 0);
    }
}

// ratio: bar length, from 0 to 1
void UI::setCard(ValueCard& card, const char* value, const char* caption, float ratio) {
    lv_label_set_text(card.value, value);
    lv_label_set_text(card.caption, caption);
    lv_bar_set_value(card.bar, (int)(constrain(ratio, 0.0f, 1.0f) * 1000), LV_ANIM_OFF);
}

void UI::updateValues() {
    // When not connected, show "---" for every value
    if (!bmsHandler->isReady()) {
        lv_arc_set_value(socArc, 0);
        lv_label_set_text(socLabel, "---");
        lv_label_set_text(statusLabel, tr().statusUnknown);
        lv_obj_set_style_text_color(statusLabel, lv_color_hex(COLOR_RED), 0);
        setCard(voltageCard, "---", "", 0);
        setCard(powerCard, "---", "", 0);
        setCard(temperatureCard, "---", "", 0);
        setCard(capacityCard, "---", "", 0);
        return;
    }

    char value[32];
    char caption[32];
    const float voltage = bmsHandler->getTotalVoltage();
    const float current = bmsHandler->getCurrent();
    const float power = bmsHandler->getPower();
    peakPower = max(peakPower, fabsf(power));

    // Color based on the SOC level
    const int soc = bmsHandler->getSOC();
    uint32_t socColor = soc < 20 ? COLOR_RED : soc < 50 ? COLOR_AMBER : COLOR_GREEN;
    lv_arc_set_value(socArc, soc);
    lv_obj_set_style_arc_color(socArc, lv_color_hex(socColor), LV_PART_INDICATOR);
    snprintf(value, sizeof(value), "%d%%", soc);
    lv_label_set_text(socLabel, value);

    if (current < -CURRENT_THRESHOLD_A) {
        lv_label_set_text(statusLabel, tr().statusDischarging);
        lv_obj_set_style_text_color(statusLabel, lv_color_hex(COLOR_AMBER), 0);
    } else if (current > CURRENT_THRESHOLD_A) {
        lv_label_set_text(statusLabel, tr().statusCharging);
        lv_obj_set_style_text_color(statusLabel, lv_color_hex(COLOR_BLUE), 0);
    } else {
        lv_label_set_text(statusLabel, tr().statusIdle);
        lv_obj_set_style_text_color(statusLabel, lv_color_hex(COLOR_MUTED), 0);
    }

    snprintf(value, sizeof(value), "%.1f V", voltage);
    snprintf(caption, sizeof(caption), "%.1f A", current);
    setCard(voltageCard, value, caption,
            (voltage - BATTERY_VOLTAGE_MIN) / (BATTERY_VOLTAGE_MAX - BATTERY_VOLTAGE_MIN));

    snprintf(value, sizeof(value), "%.0f W", power);
    snprintf(caption, sizeof(caption), "%s %.0f W", tr().peak, peakPower);
    setCard(powerCard, value, caption, fabsf(power) / POWER_BAR_MAX);

    const int temperature = bmsHandler->getTemperature();
    snprintf(value, sizeof(value), "%d °C", temperature);
    snprintf(caption, sizeof(caption), "MOSFET %d°", bmsHandler->getMosfetTemperature());
    setCard(temperatureCard, value, caption, temperature / 60.0f);

    const float remaining = bmsHandler->getRemainingCapacity();
    const float full = bmsHandler->getFullCapacity();
    snprintf(value, sizeof(value), remaining < 100 ? "%.1f Ah" : "%.0f Ah", remaining);
    snprintf(caption, sizeof(caption), "/ %.0f Ah", full);
    setCard(capacityCard, value, caption, full > 0 ? remaining / full : 0);
}

// ---------------------------------------------------------------------------
// Lights
// ---------------------------------------------------------------------------

UI::LightButton UI::createLightButton(int x, Icon icon, const char* Strings::*name) {
    LightButton button;
    button.card = themeCard(pages[PAGE_LIGHTS], x, HEADER_HEIGHT + 2, 225, 250);
    makeClickable(button.card, onLightButton, this);

    button.icon = themeIcon(button.card, icon);
    lv_obj_align(button.icon, LV_ALIGN_TOP_MID, 0, 45);

    lv_obj_t* label = themeLabel(button.card, &lv_font_montserrat_18, COLOR_TEXT);
    addText(label, name);
    lv_obj_align(label, LV_ALIGN_TOP_MID, 0, 150);

    button.state = themeLabel(button.card, &lv_font_montserrat_16, COLOR_MUTED);
    lv_obj_align(button.state, LV_ALIGN_TOP_MID, 0, 185);
    return button;
}

void UI::createLightsPage() {
    lowBeams = createLightButton(PAGE_MARGIN, ICON_LOW_BEAM, &Strings::lowBeams);
    beacon = createLightButton(LV_HOR_RES - PAGE_MARGIN - 225, ICON_BEACON, &Strings::beacon);
    updateLights();
}

static void setLightState(lv_obj_t* card, lv_obj_t* icon, lv_obj_t* state, bool on, uint32_t color) {
    lv_color_t active = lv_color_hex(on ? color : COLOR_MUTED);
    setHighlight(card, on, color);
    lv_obj_set_style_bg_color(card, on ? lv_color_mix(lv_color_hex(color), lv_color_hex(COLOR_CARD), LV_OPA_20)
                                       : lv_color_hex(COLOR_CARD), 0);
    lv_obj_set_style_text_color(icon, active, 0);
    lv_obj_set_style_text_color(state, active, 0);
    lv_label_set_text(state, on ? "ON" : "OFF");
}

void UI::updateLights() {
    setLightState(lowBeams.card, lowBeams.icon, lowBeams.state, lowBeamOn, COLOR_GREEN);
    setLightState(beacon.card, beacon.icon, beacon.state, beaconOn, COLOR_AMBER);
}

void UI::onLightButton(lv_event_t* e) {
    UI* self = (UI*)lv_event_get_user_data(e);

    if (lv_event_get_target(e) == self->lowBeams.card) {
        self->lowBeamOn = !self->lowBeamOn;
        digitalWrite(PIN_LOW_BEAM, self->lowBeamOn ? HIGH : LOW);
    } else {
        self->beaconOn = !self->beaconOn;
        digitalWrite(PIN_BEACON, self->beaconOn ? HIGH : LOW);
    }
    self->updateLights();
}

// ---------------------------------------------------------------------------
// History
// ---------------------------------------------------------------------------

void UI::createHistoryPage() {
    lv_obj_t* page = pages[PAGE_HISTORY];

    // One tab per metric
    for (int i = 0; i < METRIC_COUNT; i++) {
        metricTabs[i] = themeCard(page, PAGE_MARGIN + i * 106, HEADER_HEIGHT + 2, 100, 36);
        makeClickable(metricTabs[i], onMetricTab, this);
        lv_obj_t* label = themeLabel(metricTabs[i], &lv_font_montserrat_16, COLOR_TEXT);
        addText(label, METRICS[i].name);
        lv_obj_center(label);
    }

    historyValue = themeLabel(page, &lv_font_montserrat_28, COLOR_TEXT);
    lv_obj_align(historyValue, LV_ALIGN_TOP_RIGHT, -(PAGE_MARGIN + 2), HEADER_HEIGHT + 4);

    historyChart.create(page, PAGE_MARGIN, 84, LV_HOR_RES - 2 * PAGE_MARGIN, 178);

    for (int i = 0; i < 3; i++) {
        historyStats[i] = themeLabel(page, &lv_font_montserrat_16, COLOR_MUTED);
        lv_label_set_recolor(historyStats[i], true);
        lv_obj_align(historyStats[i], LV_ALIGN_TOP_MID, (i - 1) * 155, 271);
    }
}

void UI::updateHistory() {
    const MetricInfo& info = METRICS[historyMetric];

    for (int i = 0; i < METRIC_COUNT; i++) {
        setHighlight(metricTabs[i], i == historyMetric, METRICS[i].color);
        lv_obj_set_style_text_color(lv_obj_get_child(metricTabs[i], 0),
                                    lv_color_hex(i == historyMetric ? METRICS[i].color : COLOR_MUTED), 0);
    }
    historyChart.show(historyMetric, info.color);

    if (bmsHandler->isReady()) {
        const float values[METRIC_COUNT] = {bmsHandler->getPower(), bmsHandler->getCurrent(), bmsHandler->getTotalVoltage()};
        char text[24];
        snprintf(text, sizeof(text), "%.*f %s", info.decimals, values[historyMetric], info.unit);
        lv_label_set_text(historyValue, text);
    } else {
        lv_label_set_text(historyValue, "---");
    }

    float stats[3];
    const char* names[3] = {"Min", tr().average, "Max"};
    bool hasData = historyChart.getStats(stats[0], stats[1], stats[2]);
    for (int i = 0; i < 3; i++) {
        char text[48];
        if (hasData) {
            snprintf(text, sizeof(text), "%s  #F2F7F9 %.*f %s#", names[i], info.decimals, stats[i], info.unit);
        } else {
            snprintf(text, sizeof(text), "%s  ---", names[i]);
        }
        lv_label_set_text(historyStats[i], text);
    }
}

void UI::onMetricTab(lv_event_t* e) {
    UI* self = (UI*)lv_event_get_user_data(e);

    for (int i = 0; i < METRIC_COUNT; i++) {
        if (lv_event_get_target(e) == self->metricTabs[i]) {
            self->historyMetric = (Metric)i;
        }
    }
    self->updateHistory();
}

// ---------------------------------------------------------------------------
// Settings and language
// ---------------------------------------------------------------------------

void UI::createSettingsPage() {
    lv_obj_t* page = pages[PAGE_SETTINGS];

    lv_obj_t* label = themeLabel(page, &lv_font_montserrat_16, COLOR_MUTED);
    addText(label, &Strings::languageLabel);
    lv_obj_set_pos(label, PAGE_MARGIN + 2, 62);

    // One button per language, side by side
    for (int i = 0; i < LANG_COUNT; i++) {
        languageButtons[i] = themeCard(page, PAGE_MARGIN + i * 235, 92, 225, 90);
        makeClickable(languageButtons[i], onLanguageButton, this);
        lv_obj_t* name = themeLabel(languageButtons[i], &lv_font_montserrat_20, COLOR_TEXT);
        lv_label_set_text(name, tr((Language)i).languageName);
        lv_obj_center(name);
    }

    lv_obj_t* version = themeLabel(page, &lv_font_montserrat_14, COLOR_MUTED);
    lv_label_set_text(version, "CyberGaucho v" FIRMWARE_VERSION);
    lv_obj_align(version, LV_ALIGN_BOTTOM_MID, 0, -34);

    updateLanguageButtons();
}

void UI::updateLanguageButtons() {
    for (int i = 0; i < LANG_COUNT; i++) {
        bool selected = (i == languageGet());
        setHighlight(languageButtons[i], selected, COLOR_CYAN);
        lv_obj_set_style_text_color(lv_obj_get_child(languageButtons[i], 0),
                                    lv_color_hex(selected ? COLOR_CYAN : COLOR_MUTED), 0);
    }
}

void UI::onLanguageButton(lv_event_t* e) {
    UI* self = (UI*)lv_event_get_user_data(e);

    for (int i = 0; i < LANG_COUNT; i++) {
        if (lv_event_get_target(e) == self->languageButtons[i] && i != languageGet()) {
            languageSet((Language)i);
            self->applyLanguage();
            return;
        }
    }
}

// Sets a text that follows the current language
void UI::addText(lv_obj_t* label, const char* Strings::*text) {
    lv_label_set_text(label, tr().*text);
    texts.push_back({label, text});
}

void UI::applyLanguage() {
    for (const Text& t : texts) {
        lv_label_set_text(t.label, tr().*(t.text));
    }
    updateLanguageButtons();
    updateHeader();
    updateValues();
    updateHistory();
}

// ---------------------------------------------------------------------------
// Periodic update and page switching
// ---------------------------------------------------------------------------

void UI::onUpdateTimer(lv_timer_t* timer) {
    UI* self = (UI*)timer->user_data;
    BMSHandler* bms = self->bmsHandler;

    if (bms->isReady()) {
        const float sample[METRIC_COUNT] = {bms->getPower(), bms->getCurrent(), bms->getTotalVoltage()};
        self->historyChart.addSample(sample);
    }
    self->updateHeader();
    self->updateValues();
    self->updateHistory();
}

void UI::onGesture(lv_event_t* e) {
    UI* self = (UI*)lv_event_get_user_data(e);
    lv_indev_t* indev = lv_indev_get_act();
    lv_dir_t dir = lv_indev_get_gesture_dir(indev);

    // Ignore the release: a swipe that starts on a button must not press it
    lv_indev_wait_release(indev);

    if (dir == LV_DIR_LEFT) {
        self->showPage(self->currentPage + 1);
    } else if (dir == LV_DIR_RIGHT) {
        self->showPage(self->currentPage - 1);
    }
}

// The change is immediate: this display draws about 20 full frames per second,
// so a sliding animation would look jerky.
void UI::showPage(int targetPage) {
    if (targetPage < 0 || targetPage >= PAGE_COUNT || targetPage == currentPage) return;

    lv_obj_add_flag(pages[currentPage], LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(pages[targetPage], LV_OBJ_FLAG_HIDDEN);
    currentPage = targetPage;
    updateHeader();
}
