#ifndef SPLASH_SCREEN_H
#define SPLASH_SCREEN_H

#include <lvgl.h>
#include <Arduino.h>

class SplashScreen {
public:
    SplashScreen();
    ~SplashScreen();
    
    void init();
    void destroy();
    
    // Completion callback
    typedef void (*OnCompletedCallback)(void* userData);
    void setOnCompletedCallback(OnCompletedCallback callback, void* userData);
    
private:
    lv_obj_t *splashScreen;
    lv_obj_t *logoLabel;
    lv_obj_t *subLabel;
    lv_obj_t *progressBar;
    lv_obj_t *loadingText;
    lv_timer_t *splashTimer;
    
    OnCompletedCallback onCompletedCallback;
    void* callbackUserData;
    
    static void splashTimerCb(lv_timer_t *timer);
};

#endif // SPLASH_SCREEN_H