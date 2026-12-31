#include "Language.h"
#include "../../config.h"
#include <Preferences.h>

// Same order as the Language enum
static const Strings STRINGS[LANG_COUNT] = {
    {
        .languageName = "English",
        .splashSubtitle = "BATTERY MONITORING SYSTEM",
        .splashLoading = "Starting monitoring system...",
        .shutdownMessage = "Shutting down...",
        .voltage = "Voltage",
        .temperature = "Temperature",
        .power = "Power",
        .capacity = "Capacity",
        .peak = "Peak",
        .statusUnknown = "Not connected",
        .statusCharging = "Charging",
        .statusDischarging = "Discharging",
        .statusIdle = "Idle",
        .lightsTitle = "Lights",
        .lowBeams = "Low beams",
        .beacon = "Beacon",
        .historyTitle = "Battery history",
        .current = "Current",
        .average = "Avg",
        .settingsTitle = "Settings",
        .languageLabel = "Language",
    },
    {
        .languageName = "Italiano",
        .splashSubtitle = "SISTEMA DI MONITORAGGIO BATTERIA",
        .splashLoading = "Avvio sistema di monitoraggio...",
        .shutdownMessage = "Spegnimento in corso...",
        .voltage = "Tensione",
        .temperature = "Temperatura",
        .power = "Potenza",
        .capacity = "Capacita'",
        .peak = "Picco",
        .statusUnknown = "Non connesso",
        .statusCharging = "In carica",
        .statusDischarging = "In uso",
        .statusIdle = "A riposo",
        .lightsTitle = "Luci",
        .lowBeams = "Anabbaglianti",
        .beacon = "Lampeggiante",
        .historyTitle = "Storico batteria",
        .current = "Corrente",
        .average = "Media",
        .settingsTitle = "Impostazioni",
        .languageLabel = "Lingua",
    },
};

static const char* PREFS_NAMESPACE = "cybergaucho";
static const char* PREFS_LANGUAGE = "language";

static Language currentLanguage = DEFAULT_LANGUAGE;

void languageLoad() {
    Preferences prefs;
    if (!prefs.begin(PREFS_NAMESPACE, true)) return;  // Nothing saved yet

    uint8_t saved = prefs.getUChar(PREFS_LANGUAGE, DEFAULT_LANGUAGE);
    prefs.end();
    if (saved < LANG_COUNT) {
        currentLanguage = (Language)saved;
    }
}

void languageSet(Language language) {
    currentLanguage = language;

    Preferences prefs;
    if (!prefs.begin(PREFS_NAMESPACE, false)) {
        Serial.println("Could not save the language");
        return;
    }
    prefs.putUChar(PREFS_LANGUAGE, language);
    prefs.end();
}

Language languageGet() {
    return currentLanguage;
}

const Strings& tr() {
    return STRINGS[currentLanguage];
}

const Strings& tr(Language language) {
    return STRINGS[language];
}
