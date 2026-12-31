#ifndef LANGUAGE_H
#define LANGUAGE_H

enum Language { LANG_ENGLISH, LANG_ITALIAN, LANG_COUNT };

// Every text shown on the display. The built-in fonts only include ASCII and
// the degree sign, so accented letters are not available.
struct Strings {
    const char* languageName;

    const char* splashSubtitle;
    const char* splashLoading;
    const char* shutdownMessage;

    const char* voltage;
    const char* temperature;
    const char* power;
    const char* capacity;
    const char* peak;
    const char* statusUnknown;
    const char* statusCharging;
    const char* statusDischarging;
    const char* statusIdle;

    const char* lightsTitle;
    const char* lowBeams;
    const char* beacon;

    const char* historyTitle;
    const char* current;
    const char* average;

    const char* settingsTitle;
    const char* languageLabel;
};

// Loads the saved language, or DEFAULT_LANGUAGE on first use
void languageLoad();

// Changes the language and saves it to flash
void languageSet(Language language);

Language languageGet();

// Texts in the current language
const Strings& tr();

// Texts in a specific language
const Strings& tr(Language language);

#endif // LANGUAGE_H
