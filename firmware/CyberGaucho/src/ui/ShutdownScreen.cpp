#include "ShutdownScreen.h"
#include "Language.h"
#include <stdlib.h>

ShutdownScreen::ShutdownScreen() : 
    shutdownScreen(NULL),
    logoLabel(NULL),
    messageLabel(NULL),
    shutdownTimer(NULL),
    onCompletedCallback(NULL),
    callbackUserData(NULL) {
}

ShutdownScreen::~ShutdownScreen() {
    destroy();
}

void ShutdownScreen::init() {
    Serial.println("Shutdown screen started");
    
    // Create the screen
    shutdownScreen = lv_obj_create(NULL);
    lv_obj_set_size(shutdownScreen, LV_HOR_RES, LV_VER_RES);
    lv_obj_clear_flag(shutdownScreen, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(shutdownScreen, lv_color_hex(0x000000), 0);
    lv_scr_load(shutdownScreen);
    
    // "CYBER GAUCHO" logo with glow effect
    logoLabel = lv_label_create(shutdownScreen);
    lv_label_set_text(logoLabel, "CYBER GAUCHO");
    lv_obj_set_style_text_font(logoLabel, &lv_font_montserrat_28, 0);
    lv_obj_set_style_text_color(logoLabel, lv_color_hex(0x00FFFF), 0);
    lv_obj_set_style_shadow_width(logoLabel, 15, 0);
    lv_obj_set_style_shadow_color(logoLabel, lv_color_hex(0x00FFFF), 0);
    lv_obj_set_style_shadow_opa(logoLabel, LV_OPA_50, 0);
    lv_obj_align(logoLabel, LV_ALIGN_CENTER, 0, -30);
    
    // Shutdown message
    messageLabel = lv_label_create(shutdownScreen);
    lv_label_set_text(messageLabel, tr().shutdownMessage);
    lv_obj_set_style_text_font(messageLabel, &lv_font_montserrat_18, 0);
    lv_obj_set_style_text_color(messageLabel, lv_color_hex(0xFFFFFF), 0);
    lv_obj_align(messageLabel, LV_ALIGN_CENTER, 0, 30);
    
    // Fade-in animation
    lv_obj_set_style_opa(logoLabel, LV_OPA_0, 0);
    lv_obj_set_style_opa(messageLabel, LV_OPA_0, 0);
    
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, logoLabel);
    lv_anim_set_values(&a, LV_OPA_0, LV_OPA_COVER);
    lv_anim_set_time(&a, 500);
    lv_anim_set_exec_cb(&a, [](void* obj, int32_t v) {
        lv_obj_set_style_opa((lv_obj_t*)obj, v, 0);
    });
    lv_anim_start(&a);
    
    lv_anim_init(&a);
    lv_anim_set_var(&a, messageLabel);
    lv_anim_set_values(&a, LV_OPA_0, LV_OPA_COVER);
    lv_anim_set_time(&a, 500);
    lv_anim_set_delay(&a, 300);
    lv_anim_set_exec_cb(&a, [](void* obj, int32_t v) {
        lv_obj_set_style_opa((lv_obj_t*)obj, v, 0);
    });
    lv_anim_start(&a);
    
    // Completion timer
    shutdownTimer = lv_timer_create(shutdownTimerCb, 2000, this);
}

void ShutdownScreen::shutdownTimerCb(lv_timer_t *timer) {
    ShutdownScreen *instance = (ShutdownScreen*)timer->user_data;
    
    // Delete the timer
    lv_timer_del(timer);
    instance->shutdownTimer = NULL;
    
    // Fade-out animation
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, instance->shutdownScreen);
    lv_anim_set_values(&a, LV_OPA_COVER, LV_OPA_0);
    lv_anim_set_time(&a, 500);
    lv_anim_set_exec_cb(&a, [](void* obj, int32_t v) {
        lv_obj_set_style_opa((lv_obj_t*)obj, v, 0);
    });
    
    // Call the completion callback after the fade-out
    lv_timer_t *fadeTimer = lv_timer_create([](lv_timer_t *t) {
        ShutdownScreen *instance = (ShutdownScreen*)t->user_data;
        
        // Call the callback
        if (instance->onCompletedCallback) {
            instance->onCompletedCallback(instance->callbackUserData);
        }
        
        // Destroy the shutdown screen
        instance->destroy();
        
        // Delete the timer
        lv_timer_del(t);
    }, 500, instance);
    
    lv_anim_start(&a);
}

void ShutdownScreen::destroy() {
    // Stop the timer first, if still running
    if (shutdownTimer) {
        lv_timer_del(shutdownTimer);
        shutdownTimer = NULL;
    }
    
    // Deleting the screen also deletes all its children
    if (shutdownScreen) {
        lv_obj_del(shutdownScreen);
        shutdownScreen = NULL;
        logoLabel = NULL;
        messageLabel = NULL;
    }
}

void ShutdownScreen::setOnCompletedCallback(OnCompletedCallback callback, void* userData) {
    onCompletedCallback = callback;
    callbackUserData = userData;
}
