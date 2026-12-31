#ifndef UI_H
#define UI_H

#include <lvgl.h>
#include <vector>
#include "../bms/BMSHandler.h"
#include "HistoryChart.h"
#include "Language.h"
#include "Theme.h"

class UI {
public:
    // Shows the splash screen, then creates the dashboard.
    // Call between bsp_display_lock() and bsp_display_unlock().
    void init(BMSHandler* handler);

private:
    // Pages, from left to right (swipe to change)
    enum Page { PAGE_HOME, PAGE_LIGHTS, PAGE_HISTORY, PAGE_SETTINGS, PAGE_COUNT };

    // Card with a title, a large value, a bar and a caption
    struct ValueCard {
        lv_obj_t* value;
        lv_obj_t* bar;
        lv_obj_t* caption;
    };

    struct LightButton {
        lv_obj_t* card;
        lv_obj_t* icon;
        lv_obj_t* state;
    };

    BMSHandler* bmsHandler = nullptr;
    int currentPage = PAGE_HOME;

    lv_obj_t* mainScreen = nullptr;
    lv_obj_t* pageTitle = nullptr;
    lv_obj_t* connectionStatus = nullptr;
    lv_obj_t* pages[PAGE_COUNT] = {};
    lv_obj_t* pageDots[PAGE_COUNT] = {};

    // Home page
    lv_obj_t* socArc = nullptr;
    lv_obj_t* socLabel = nullptr;
    lv_obj_t* statusLabel = nullptr;
    ValueCard voltageCard = {};
    ValueCard powerCard = {};
    ValueCard temperatureCard = {};
    ValueCard capacityCard = {};
    float peakPower = 0;

    // Lights page
    LightButton lowBeams = {};
    LightButton beacon = {};
    bool lowBeamOn = false;
    bool beaconOn = false;

    // History page
    HistoryChart historyChart;
    Metric historyMetric = METRIC_POWER;
    lv_obj_t* metricTabs[METRIC_COUNT] = {};
    lv_obj_t* historyValue = nullptr;
    lv_obj_t* historyStats[3] = {};  // Minimum, average, maximum

    // Settings page
    lv_obj_t* languageButtons[LANG_COUNT] = {};

    // Labels to update when the language changes
    struct Text {
        lv_obj_t* label;
        const char* Strings::*text;
    };
    std::vector<Text> texts;

    void createUI();
    void createHeader();
    void createPageDots();
    void createHomePage();
    void createLightsPage();
    void createHistoryPage();
    void createSettingsPage();
    ValueCard createValueCard(int x, int y, const char* Strings::*title, uint32_t color);
    LightButton createLightButton(int x, Icon icon, const char* Strings::*name);

    void updateHeader();
    void updateValues();
    void updateLights();
    void updateHistory();
    void updateLanguageButtons();
    void setCard(ValueCard& card, const char* value, const char* caption, float ratio);

    void showPage(int targetPage);
    void addText(lv_obj_t* label, const char* Strings::*text);
    void applyLanguage();

    // LVGL callbacks
    static void onSplashScreenCompleted(void* userData);
    static void onUpdateTimer(lv_timer_t* timer);
    static void onGesture(lv_event_t* e);
    static void onLightButton(lv_event_t* e);
    static void onMetricTab(lv_event_t* e);
    static void onLanguageButton(lv_event_t* e);
};

#endif // UI_H
