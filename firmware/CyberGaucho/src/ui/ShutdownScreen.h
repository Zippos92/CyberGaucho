#ifndef SHUTDOWN_SCREEN_H
#define SHUTDOWN_SCREEN_H

#include <lvgl.h>
#include <Arduino.h>

class ShutdownScreen {
public:
    ShutdownScreen();
    ~ShutdownScreen();
    
    void init();
    void destroy();
    bool isActive() { return shutdownScreen != NULL; }
    
    // Completion callback
    typedef void (*OnCompletedCallback)(void* userData);
    void setOnCompletedCallback(OnCompletedCallback callback, void* userData);
    
private:
    lv_obj_t *shutdownScreen;
    lv_obj_t *logoLabel;
    lv_obj_t *messageLabel;
    lv_timer_t *shutdownTimer;
    
    OnCompletedCallback onCompletedCallback;
    void* callbackUserData;
    
    static void shutdownTimerCb(lv_timer_t *timer);
};

#endif // SHUTDOWN_SCREEN_H