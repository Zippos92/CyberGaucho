#include "HistoryChart.h"
#include "Theme.h"
#include <Arduino.h>
#include <math.h>
#include <string.h>

// Space around the plot area
#define PLOT_LEFT   48
#define PLOT_RIGHT  12
#define PLOT_TOP    14
#define PLOT_BOTTOM 24
#define FILL_COLUMN 2  // Width of the columns that fill the area, in pixels

// Smallest range on the vertical axis, so that noise does not fill the chart
static const float MIN_SPAN[METRIC_COUNT] = {40.0f, 4.0f, 0.4f};

// Rounds up to 1, 2 or 5 times a power of ten
static float niceStep(float value) {
    float magnitude = powf(10.0f, floorf(log10f(value)));
    float ratio = value / magnitude;
    if (ratio <= 1.0f) return magnitude;
    if (ratio <= 2.0f) return 2.0f * magnitude;
    if (ratio <= 5.0f) return 5.0f * magnitude;
    return 10.0f * magnitude;
}

void HistoryChart::create(lv_obj_t* parent, int x, int y, int width, int height) {
    obj = themeCard(parent, x, y, width, height);
    lv_obj_add_event_cb(obj, onDraw, LV_EVENT_DRAW_MAIN, this);
}

bool HistoryChart::addSample(const float values[METRIC_COUNT]) {
    for (int m = 0; m < METRIC_COUNT; m++) {
        sampleSum[m] += values[m];
    }
    if (++sampleCount < HISTORY_SECONDS_PER_POINT) return false;

    bool full = (pointCount == HISTORY_POINTS);
    for (int m = 0; m < METRIC_COUNT; m++) {
        if (full) {
            memmove(&points[m][0], &points[m][1], (HISTORY_POINTS - 1) * sizeof(float));
        }
        points[m][full ? HISTORY_POINTS - 1 : pointCount] = sampleSum[m] / sampleCount;
        sampleSum[m] = 0;
    }
    if (!full) pointCount++;
    sampleCount = 0;

    lv_obj_invalidate(obj);
    return true;
}

void HistoryChart::show(Metric newMetric, uint32_t newColor) {
    metric = newMetric;
    color = lv_color_hex(newColor);
    lv_obj_invalidate(obj);
}

bool HistoryChart::getStats(float& minimum, float& average, float& maximum) const {
    if (pointCount == 0) return false;

    const float* p = points[metric];
    float sum = 0;
    minimum = maximum = p[0];
    for (int i = 0; i < pointCount; i++) {
        minimum = min(minimum, p[i]);
        maximum = max(maximum, p[i]);
        sum += p[i];
    }
    average = sum / pointCount;
    return true;
}

void HistoryChart::onDraw(lv_event_t* e) {
    ((HistoryChart*)lv_event_get_user_data(e))->draw(lv_event_get_draw_ctx(e));
}

void HistoryChart::draw(lv_draw_ctx_t* ctx) {
    lv_area_t area;
    lv_obj_get_coords(obj, &area);
    const int left = area.x1 + PLOT_LEFT;
    const int right = area.x2 - PLOT_RIGHT;
    const int top = area.y1 + PLOT_TOP;
    const int bottom = area.y2 - PLOT_BOTTOM;

    // Vertical range. Voltage never gets near zero, the others always show it.
    float low = 0, high = 0, average;
    bool hasData = getStats(low, average, high);
    if (metric != METRIC_VOLTAGE) {
        low = min(low, 0.0f);
        high = max(high, 0.0f);
    }
    float missing = MIN_SPAN[metric] - (high - low);
    if (missing > 0) {
        // Grow towards the side that has data
        if (metric == METRIC_VOLTAGE) {
            low -= missing / 2;
            high += missing / 2;
        } else if (-low > high) {
            low -= missing;
        } else {
            high += missing;
        }
    }
    const float step = niceStep((high - low) / 5);
    low = floorf(low / step + 0.001f) * step;
    high = ceilf(high / step - 0.001f) * step;

    auto toY = [&](float value) {
        return bottom - (int)lroundf((value - low) * (bottom - top) / (high - low));
    };
    auto toX = [&](int index) {
        return right - (pointCount - 1 - index) * (right - left) / (HISTORY_POINTS - 1);
    };

    // Grid and vertical axis
    lv_draw_line_dsc_t line;
    lv_draw_line_dsc_init(&line);
    lv_draw_label_dsc_t text;
    lv_draw_label_dsc_init(&text);
    text.font = &lv_font_montserrat_12;
    text.color = lv_color_hex(COLOR_MUTED);
    text.align = LV_TEXT_ALIGN_RIGHT;

    char buffer[16];
    const int steps = (int)lroundf((high - low) / step);
    for (int i = 0; i <= steps && hasData; i++) {
        float value = low + i * step;
        bool isZero = fabsf(value) < step / 100;
        lv_coord_t y = toY(value);
        lv_point_t a = {(lv_coord_t)left, y};
        lv_point_t b = {(lv_coord_t)right, y};
        line.color = lv_color_hex(isZero ? COLOR_MUTED : COLOR_TRACK);
        line.width = 1;
        lv_draw_line(ctx, &line, &a, &b);

        snprintf(buffer, sizeof(buffer), "%.*f", step < 0.1f ? 2 : step < 1.0f ? 1 : 0, isZero ? 0.0f : value);
        lv_area_t box = {(lv_coord_t)(area.x1 + 2), (lv_coord_t)(y - 7), (lv_coord_t)(left - 7), (lv_coord_t)(y + 8)};
        lv_draw_label(ctx, &text, &box, buffer, NULL);
    }

    // Time axis
    const int totalSeconds = HISTORY_POINTS * HISTORY_SECONDS_PER_POINT;
    for (int i = 0; i <= 5 && hasData; i++) {
        int x = left + i * (right - left) / 5;
        int seconds = totalSeconds - i * totalSeconds / 5;
        snprintf(buffer, sizeof(buffer), seconds ? "-%d:%02d" : "0", seconds / 60, seconds % 60);
        text.align = (i == 5) ? LV_TEXT_ALIGN_RIGHT : LV_TEXT_ALIGN_CENTER;
        lv_area_t box = {(lv_coord_t)(x - 30), (lv_coord_t)(bottom + 6), (lv_coord_t)(i == 5 ? x : x + 30), (lv_coord_t)(area.y2 - 2)};
        lv_draw_label(ctx, &text, &box, buffer, NULL);
    }

    if (pointCount < 2) return;
    const float* p = points[metric];

    // Area between the line and zero, or the bottom for voltage
    lv_draw_rect_dsc_t fill;
    lv_draw_rect_dsc_init(&fill);
    fill.bg_color = color;
    fill.bg_opa = LV_OPA_20;
    const int baseline = (metric == METRIC_VOLTAGE) ? bottom : toY(0);
    int index = 0;
    for (int x = toX(0); x < right; x += FILL_COLUMN) {
        while (index < pointCount - 2 && toX(index + 1) <= x) index++;
        int x1 = toX(index), x2 = toX(index + 1);
        float value = p[index] + (p[index + 1] - p[index]) * (x - x1) / max(1, x2 - x1);
        int y = toY(value);
        if (y == baseline) continue;
        lv_area_t column = {(lv_coord_t)x, (lv_coord_t)min(y, baseline),
                            (lv_coord_t)min(x + FILL_COLUMN - 1, right), (lv_coord_t)max(y, baseline)};
        lv_draw_rect(ctx, &fill, &column);
    }

    // Line and last point
    line.color = color;
    line.width = 3;
    line.round_start = 1;
    line.round_end = 1;
    for (int i = 1; i < pointCount; i++) {
        lv_point_t a = {(lv_coord_t)toX(i - 1), (lv_coord_t)toY(p[i - 1])};
        lv_point_t b = {(lv_coord_t)toX(i), (lv_coord_t)toY(p[i])};
        lv_draw_line(ctx, &line, &a, &b);
    }
    lv_draw_rect_dsc_t dot;
    lv_draw_rect_dsc_init(&dot);
    dot.bg_color = lv_color_hex(COLOR_TEXT);
    dot.radius = LV_RADIUS_CIRCLE;
    lv_coord_t y = toY(p[pointCount - 1]);
    lv_area_t dotArea = {(lv_coord_t)(right - 4), (lv_coord_t)(y - 4), (lv_coord_t)(right + 4), (lv_coord_t)(y + 4)};
    lv_draw_rect(ctx, &dot, &dotArea);
}
