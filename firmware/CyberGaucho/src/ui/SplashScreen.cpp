#include "SplashScreen.h"
#include "Language.h"
#include "../../version.h"
#include <stdlib.h>

SplashScreen::SplashScreen() : 
    splashScreen(NULL), 
    onCompletedCallback(NULL), 
    callbackUserData(NULL),
    splashTimer(NULL) {
}

SplashScreen::~SplashScreen() {
    destroy();
}

// Start and end position of a particle
typedef struct {
    int x_start;
    int y_start;
    int x_end;
    int y_end;
} particle_data_t;

// Animation callbacks
static void logo_shadow_anim_cb(void* obj, int32_t v) {
    lv_obj_set_style_shadow_opa((lv_obj_t*)obj, v, 0);
}

static void opacity_anim_cb(void* obj, int32_t v) {
    lv_obj_set_style_text_opa((lv_obj_t*)obj, v, 0);
}

// Show the first v characters of the subtitle
static void typing_anim_cb(void* obj, int32_t v) {
    lv_label_set_text_fmt((lv_obj_t*)obj, "%.*s", (int)v, tr().splashSubtitle);
}

static void progress_anim_cb(void* var, int32_t v) {
    lv_bar_set_value((lv_obj_t*)var, v, LV_ANIM_OFF);
}

static void line_draw_anim_cb(void* obj, int32_t v) {
    static lv_point_t line_points[2];
    int width = LV_HOR_RES - 80;
    
    line_points[0].x = (LV_HOR_RES/2) - (width * v / 200);
    line_points[0].y = 0;
    line_points[1].x = (LV_HOR_RES/2) + (width * v / 200);
    line_points[1].y = 0;
    
    lv_line_set_points((lv_obj_t*)obj, line_points, 2);
}

static void pulse_opacity_anim_cb(void* obj, int32_t v) {
    lv_obj_set_style_bg_opa((lv_obj_t*)obj, v, LV_PART_INDICATOR);
}

static void text_pulse_anim_cb(void* obj, int32_t v) {
    lv_obj_set_style_text_opa((lv_obj_t*)obj, v, 0);
}

static void particle_anim_cb(void* obj, int32_t v) {
    particle_data_t* data = (particle_data_t*)lv_obj_get_user_data((lv_obj_t*)obj);
    if(data) {
        int curr_x = data->x_start + (data->x_end - data->x_start) * v / 100;
        int curr_y = data->y_start + (data->y_end - data->y_start) * v / 100;
        lv_obj_set_pos((lv_obj_t*)obj, curr_x, curr_y);
    }
}

static void fade_out_anim_cb(void* obj, int32_t v) {
    lv_obj_set_style_bg_opa((lv_obj_t*)obj, v, 0);
}

void SplashScreen::init() {
    Serial.println("Splash screen started");
    
    // Create the screen
    splashScreen = lv_obj_create(NULL);
    lv_obj_set_size(splashScreen, LV_HOR_RES, LV_VER_RES);
    lv_obj_clear_flag(splashScreen, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(splashScreen, lv_color_hex(0x000000), 0);
    lv_scr_load(splashScreen);
    
    // Container for the logo and subtitle
    lv_obj_t *contentCont = lv_obj_create(splashScreen);
    lv_obj_remove_style_all(contentCont);
    lv_obj_set_size(contentCont, LV_HOR_RES, 150);
    lv_obj_set_style_bg_opa(contentCont, LV_OPA_0, 0);
    lv_obj_align(contentCont, LV_ALIGN_CENTER, 0, -30);
    
    // "CYBER GAUCHO" logo with glow effect
    logoLabel = lv_label_create(contentCont);
    lv_label_set_text(logoLabel, "CYBER GAUCHO");
    lv_obj_set_style_text_font(logoLabel, &lv_font_montserrat_28, 0);
    lv_obj_set_style_text_color(logoLabel, lv_color_hex(0x00FFFF), 0);
    lv_obj_set_style_text_opa(logoLabel, LV_OPA_0, 0); // Starts transparent
    lv_obj_set_style_shadow_width(logoLabel, 15, 0);
    lv_obj_set_style_shadow_color(logoLabel, lv_color_hex(0x00FFFF), 0);
    lv_obj_set_style_shadow_opa(logoLabel, LV_OPA_50, 0);
    lv_obj_align(logoLabel, LV_ALIGN_TOP_MID, 0, 10);
    
    // Logo glow animation
    lv_anim_t glow_anim;
    lv_anim_init(&glow_anim);
    lv_anim_set_var(&glow_anim, logoLabel);
    lv_anim_set_time(&glow_anim, 2000);
    lv_anim_set_repeat_count(&glow_anim, LV_ANIM_REPEAT_INFINITE);
    lv_anim_set_repeat_delay(&glow_anim, 500);
    lv_anim_set_values(&glow_anim, LV_OPA_50, LV_OPA_80);
    lv_anim_set_exec_cb(&glow_anim, logo_shadow_anim_cb);
    lv_anim_start(&glow_anim);
    
    // Logo fade-in
    lv_anim_t logoFade;
    lv_anim_init(&logoFade);
    lv_anim_set_var(&logoFade, logoLabel);
    lv_anim_set_values(&logoFade, LV_OPA_0, LV_OPA_COVER);
    lv_anim_set_time(&logoFade, 800);
    lv_anim_set_exec_cb(&logoFade, opacity_anim_cb);
    lv_anim_start(&logoFade);
    
    // Subtitle with typing effect
    subLabel = lv_label_create(contentCont);
    lv_label_set_text(subLabel, "");
    lv_obj_set_style_text_font(subLabel, &lv_font_montserrat_16, 0);
    lv_obj_set_style_text_color(subLabel, lv_color_hex(0x00aa99), 0);
    lv_obj_align(subLabel, LV_ALIGN_TOP_MID, 0, 60);
    
    // Typing effect: one letter every 50 ms
    lv_anim_t typing_anim;
    lv_anim_init(&typing_anim);
    lv_anim_set_var(&typing_anim, subLabel);
    lv_anim_set_values(&typing_anim, 0, strlen(tr().splashSubtitle));
    lv_anim_set_time(&typing_anim, strlen(tr().splashSubtitle) * 50);
    lv_anim_set_exec_cb(&typing_anim, typing_anim_cb);
    lv_anim_start(&typing_anim);
    
    // Divider line with "drawing" effect
    lv_obj_t *line = lv_line_create(splashScreen);
    static lv_point_t line_points[] = {{40, 0}, {(lv_coord_t)(LV_HOR_RES-40), 0}};
    lv_line_set_points(line, line_points, 2);
    lv_obj_set_style_line_width(line, 2, 0);
    lv_obj_set_style_line_color(line, lv_color_hex(0x00aa99), 0);
    lv_obj_set_style_line_opa(line, LV_OPA_COVER, 0);
    lv_obj_align(line, LV_ALIGN_CENTER, 0, 20);
    
    // Line drawing animation
    lv_anim_t line_anim;
    lv_anim_init(&line_anim);
    lv_anim_set_var(&line_anim, line);
    lv_anim_set_values(&line_anim, 0, 100);
    lv_anim_set_time(&line_anim, 1000);
    lv_anim_set_delay(&line_anim, 800);
    lv_anim_set_exec_cb(&line_anim, line_draw_anim_cb);
    lv_anim_start(&line_anim);
    
    // Pulsing progress bar
    progressBar = lv_bar_create(splashScreen);
    lv_obj_set_size(progressBar, 200, 10);
    lv_obj_align(progressBar, LV_ALIGN_CENTER, 0, 60);
    lv_obj_set_style_bg_color(progressBar, lv_color_hex(0x001a1a), LV_PART_MAIN);
    lv_obj_set_style_bg_color(progressBar, lv_color_hex(0x00FFFF), LV_PART_INDICATOR);
    lv_obj_set_style_radius(progressBar, 5, 0);
    lv_obj_set_style_radius(progressBar, 5, LV_PART_INDICATOR);
    lv_bar_set_range(progressBar, 0, 100);
    lv_bar_set_value(progressBar, 0, LV_ANIM_OFF);
    
    // Progress bar animation
    lv_anim_t progress_anim;
    lv_anim_init(&progress_anim);
    lv_anim_set_var(&progress_anim, progressBar);
    lv_anim_set_values(&progress_anim, 0, 100);
    lv_anim_set_time(&progress_anim, 2000);
    lv_anim_set_path_cb(&progress_anim, lv_anim_path_ease_out); // Slows down towards the end
    lv_anim_set_exec_cb(&progress_anim, progress_anim_cb);
    lv_anim_start(&progress_anim);
    
    // Progress bar pulse
    lv_anim_t pulse_anim;
    lv_anim_init(&pulse_anim);
    lv_anim_set_var(&pulse_anim, progressBar);
    lv_anim_set_time(&pulse_anim, 1000);
    lv_anim_set_repeat_count(&pulse_anim, LV_ANIM_REPEAT_INFINITE);
    lv_anim_set_values(&pulse_anim, LV_OPA_80, LV_OPA_COVER);
    lv_anim_set_path_cb(&pulse_anim, lv_anim_path_ease_in_out);
    lv_anim_set_exec_cb(&pulse_anim, pulse_opacity_anim_cb);
    lv_anim_start(&pulse_anim);
    
    // Pulsing loading text
    loadingText = lv_label_create(splashScreen);
    lv_label_set_text(loadingText, tr().splashLoading);
    lv_obj_set_style_text_font(loadingText, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(loadingText, lv_color_hex(0x00FFFF), 0);
    lv_obj_align(loadingText, LV_ALIGN_CENTER, 0, 90);
    
    // Text pulse
    lv_anim_t text_pulse;
    lv_anim_init(&text_pulse);
    lv_anim_set_var(&text_pulse, loadingText);
    lv_anim_set_values(&text_pulse, LV_OPA_70, LV_OPA_COVER);
    lv_anim_set_time(&text_pulse, 800);
    lv_anim_set_repeat_count(&text_pulse, LV_ANIM_REPEAT_INFINITE);
    lv_anim_set_exec_cb(&text_pulse, text_pulse_anim_cb);
    lv_anim_start(&text_pulse);
    
    // Background particle effect (moving dots)
    for(int i = 0; i < 15; i++) {
        lv_obj_t *particle = lv_obj_create(splashScreen);
        lv_obj_set_size(particle, 3, 3);
        lv_obj_set_style_radius(particle, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_color(particle, lv_color_hex(0x00FFFF), 0);
        lv_obj_set_style_bg_opa(particle, LV_OPA_50, 0);
        
        // Random position
        int x = rand() % (LV_HOR_RES - 10) + 5;
        int y = rand() % (LV_VER_RES - 10) + 5;
        lv_obj_set_pos(particle, x, y);
        
        // Store the particle data
        particle_data_t* particle_data = (particle_data_t*)malloc(sizeof(particle_data_t));
        particle_data->x_start = x;
        particle_data->y_start = y;
        particle_data->x_end = rand() % (LV_HOR_RES - 10) + 5;
        particle_data->y_end = rand() % (LV_VER_RES - 10) + 5;
        
        // Attach the data to the particle
        lv_obj_set_user_data(particle, particle_data);
        
        // Movement animation
        lv_anim_t p_anim;
        lv_anim_init(&p_anim);
        lv_anim_set_var(&p_anim, particle);
        lv_anim_set_time(&p_anim, 2000 + (rand() % 3000));
        lv_anim_set_repeat_count(&p_anim, LV_ANIM_REPEAT_INFINITE);
        lv_anim_set_path_cb(&p_anim, lv_anim_path_ease_in_out);
        lv_anim_set_values(&p_anim, 0, 100);
        lv_anim_set_exec_cb(&p_anim, particle_anim_cb);
        lv_anim_start(&p_anim);
    }
    
    // Firmware version
    lv_obj_t *versionLabel = lv_label_create(splashScreen);
    lv_label_set_text(versionLabel, "v" FIRMWARE_VERSION);
    lv_obj_set_style_text_font(versionLabel, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(versionLabel, lv_color_hex(0x00aa99), 0);
    lv_obj_align(versionLabel, LV_ALIGN_BOTTOM_RIGHT, -10, -8);
    
    // Timer that ends the splash screen
    splashTimer = lv_timer_create(splashTimerCb, 5000, this);  // 5 seconds
}

void SplashScreen::splashTimerCb(lv_timer_t *timer) {
    Serial.println("Splash screen timer elapsed");
    
    SplashScreen *instance = (SplashScreen*)timer->user_data;
    
    // Delete the timer
    lv_timer_del(timer);
    instance->splashTimer = NULL;
    
    // Fade-out transition
    lv_obj_t *fadeRect = lv_obj_create(instance->splashScreen);
    lv_obj_set_size(fadeRect, LV_HOR_RES, LV_VER_RES);
    lv_obj_set_style_bg_color(fadeRect, lv_color_hex(0x000000), 0);
    lv_obj_set_style_bg_opa(fadeRect, LV_OPA_0, 0);
    lv_obj_set_style_border_width(fadeRect, 0, 0);
    
    lv_anim_t fade_out;
    lv_anim_init(&fade_out);
    lv_anim_set_var(&fade_out, fadeRect);
    lv_anim_set_values(&fade_out, LV_OPA_0, LV_OPA_COVER);
    lv_anim_set_time(&fade_out, 500);
    lv_anim_set_path_cb(&fade_out, lv_anim_path_ease_in);
    lv_anim_set_exec_cb(&fade_out, fade_out_anim_cb);
    
    // Call the completion callback once the fade has finished
    lv_timer_t *fadeTimer = lv_timer_create([](lv_timer_t *t) {
        // Get the instance
        SplashScreen *instance = (SplashScreen*)t->user_data;
        
        // Call the callback
        if (instance->onCompletedCallback) {
            instance->onCompletedCallback(instance->callbackUserData);
        } else {
            Serial.println("ERROR: splash screen callback not set");
        }
        
        // Destroy the splash screen
        instance->destroy();
        
        // Delete the timer
        lv_timer_del(t);
    }, 500, instance);  // 500 ms: duration of the fade
    
    lv_anim_start(&fade_out);
}

void SplashScreen::destroy() {
    // Explicitly delete all objects
    if (splashScreen) {
        // Free the memory of all particles
        uint32_t i;
        for(i = 0; i < lv_obj_get_child_cnt(splashScreen); i++) {
            lv_obj_t* child = lv_obj_get_child(splashScreen, i);
            particle_data_t* data = (particle_data_t*)lv_obj_get_user_data(child);
            if(data) {
                free(data);
            }
        }
        
        lv_obj_del(splashScreen);
        splashScreen = NULL;
    }
}

void SplashScreen::setOnCompletedCallback(OnCompletedCallback callback, void* userData) {
    onCompletedCallback = callback;
    callbackUserData = userData;
}
