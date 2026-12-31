#include "Theme.h"

lv_obj_t* themeCard(lv_obj_t* parent, int x, int y, int width, int height) {
    lv_obj_t* card = lv_obj_create(parent);
    lv_obj_remove_style_all(card);
    lv_obj_set_pos(card, x, y);
    lv_obj_set_size(card, width, height);
    lv_obj_set_style_radius(card, 12, 0);
    lv_obj_set_style_bg_color(card, lv_color_hex(COLOR_CARD), 0);
    lv_obj_set_style_bg_opa(card, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(card, lv_color_hex(COLOR_BORDER), 0);
    lv_obj_set_style_border_width(card, 1, 0);
    lv_obj_clear_flag(card, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    return card;
}

lv_obj_t* themeLabel(lv_obj_t* parent, const lv_font_t* font, uint32_t color) {
    lv_obj_t* label = lv_label_create(parent);
    lv_label_set_text(label, "");
    lv_obj_set_style_text_font(label, font, 0);
    lv_obj_set_style_text_color(label, lv_color_hex(color), 0);
    return label;
}

lv_obj_t* themeBar(lv_obj_t* parent, int width, uint32_t color) {
    lv_obj_t* bar = lv_bar_create(parent);
    lv_obj_remove_style_all(bar);
    lv_obj_set_size(bar, width, 5);
    lv_obj_set_style_radius(bar, LV_RADIUS_CIRCLE, LV_PART_MAIN);
    lv_obj_set_style_bg_color(bar, lv_color_hex(COLOR_TRACK), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(bar, LV_RADIUS_CIRCLE, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(bar, lv_color_hex(color), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_bar_set_range(bar, 0, 1000);
    return bar;
}

// ---------------------------------------------------------------------------
// Icons
// ---------------------------------------------------------------------------

struct IconPainter {
    lv_draw_ctx_t* ctx;
    lv_point_t center;
    lv_draw_line_dsc_t line;
    lv_draw_arc_dsc_t arc;

    void drawLine(int x1, int y1, int x2, int y2) {
        lv_point_t a = {(lv_coord_t)(center.x + x1), (lv_coord_t)(center.y + y1)};
        lv_point_t b = {(lv_coord_t)(center.x + x2), (lv_coord_t)(center.y + y2)};
        lv_draw_line(ctx, &line, &a, &b);
    }

    void drawArc(int x, int y, int radius, int start, int end) {
        lv_point_t c = {(lv_coord_t)(center.x + x), (lv_coord_t)(center.y + y)};
        lv_draw_arc(ctx, &arc, &c, radius, start, end);
    }
};

static void onIconDraw(lv_event_t* e) {
    lv_obj_t* obj = lv_event_get_target(e);
    Icon icon = (Icon)(intptr_t)lv_event_get_user_data(e);
    lv_color_t color = lv_obj_get_style_text_color(obj, LV_PART_MAIN);

    lv_area_t area;
    lv_obj_get_coords(obj, &area);

    IconPainter p;
    p.ctx = lv_event_get_draw_ctx(e);
    p.center.x = (area.x1 + area.x2) / 2;
    p.center.y = (area.y1 + area.y2) / 2;
    lv_draw_line_dsc_init(&p.line);
    p.line.color = color;
    p.line.width = 5;
    p.line.round_start = 1;
    p.line.round_end = 1;
    lv_draw_arc_dsc_init(&p.arc);
    p.arc.color = color;
    p.arc.width = 5;

    if (icon == ICON_LOW_BEAM) {
        // Lamp on the right, beams pointing down to the left
        p.drawLine(6, -23, 6, 23);
        p.drawArc(6, 0, 25, 270, 90);
        for (int y = -18; y <= 18; y += 12) {
            p.drawLine(-6, y, -32, y + 8);
        }
    } else {
        // Dome, base and rays
        p.drawArc(0, 6, 18, 180, 0);
        p.drawLine(-16, 6, -16, 18);
        p.drawLine(16, 6, 16, 18);
        p.drawLine(-25, 24, 25, 24);
        p.drawLine(0, -32, 0, -23);
        p.drawLine(-25, -22, -19, -16);
        p.drawLine(25, -22, 19, -16);
        p.drawLine(-36, 2, -28, 2);
        p.drawLine(36, 2, 28, 2);
    }
}

lv_obj_t* themeIcon(lv_obj_t* parent, Icon icon) {
    lv_obj_t* obj = lv_obj_create(parent);
    lv_obj_remove_style_all(obj);
    lv_obj_set_size(obj, 84, 76);
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(obj, onIconDraw, LV_EVENT_DRAW_MAIN, (void*)(intptr_t)icon);
    return obj;
}
