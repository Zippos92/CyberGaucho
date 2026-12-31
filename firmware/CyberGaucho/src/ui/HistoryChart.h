#ifndef HISTORY_CHART_H
#define HISTORY_CHART_H

#include <lvgl.h>

#define HISTORY_POINTS            100  // Points on the chart
#define HISTORY_SECONDS_PER_POINT 3    // Samples averaged into each point

enum Metric { METRIC_POWER, METRIC_CURRENT, METRIC_VOLTAGE, METRIC_COUNT };

// Line chart that shows one metric at a time, with an automatic scale and the
// area between the line and zero filled in.
class HistoryChart {
public:
    void create(lv_obj_t* parent, int x, int y, int width, int height);

    // Adds one sample per second. Returns true when a new point is ready.
    bool addSample(const float values[METRIC_COUNT]);

    void show(Metric metric, uint32_t color);

    // Range of the visible metric. Returns false if there is no data yet.
    bool getStats(float& minimum, float& average, float& maximum) const;

private:
    lv_obj_t* obj = nullptr;
    Metric metric = METRIC_POWER;
    lv_color_t color = {};

    // Oldest point first
    float points[METRIC_COUNT][HISTORY_POINTS] = {};
    int pointCount = 0;

    float sampleSum[METRIC_COUNT] = {};
    int sampleCount = 0;

    void draw(lv_draw_ctx_t* ctx);
    static void onDraw(lv_event_t* e);
};

#endif // HISTORY_CHART_H
