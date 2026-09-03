/*
 * Copyright (c) 2026 Bryce Campbell
 * Portions derived from the ZMK nice_view shield,
 * Copyright (c) 2025 The ZMK Contributors
 * SPDX-License-Identifier: MIT
 *
 * The 16ribs status screen, top to bottom in portrait: status row
 * (battery + output, stock nice!view style), ribcage logo, name, EKG
 * trace that beats on keypresses (and freezes flat when idle so the
 * MCU sleeps), layer at the bottom. Dark mode by default.
 *
 * Composition: four square 68x68 canvases drawn upright and rotated
 * 270, stacked down the portrait axis. A canvas placed at portrait row
 * P gets landscape x offset (92 - P); the status and layer canvases
 * are cropped by obj width to their visible band.
 *
 * Hard-won rule: draw traces with lv_canvas_set_px, never dozens of
 * lv_draw_line tasks in one canvas layer - each task allocates from
 * the LVGL mem pool, and ~63 of them exhausts it and hard-faults
 * before USB even enumerates.
 */

#include <zephyr/kernel.h>
#include <ctype.h>

#include <zephyr/logging/log.h>
LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#include <zmk/battery.h>
#include <zmk/display.h>
#include "status.h"
#include "ribs_logo.h"
#include <zmk/events/usb_conn_state_changed.h>
#include <zmk/event_manager.h>
#include <zmk/events/battery_state_changed.h>
#include <zmk/events/ble_active_profile_changed.h>
#include <zmk/events/endpoint_changed.h>
#include <zmk/events/layer_state_changed.h>
#include <zmk/events/position_state_changed.h>
#include <zmk/usb.h>
#include <zmk/ble.h>
#include <zmk/endpoints.h>
#include <zmk/keymap.h>

static sys_slist_t widgets = SYS_SLIST_STATIC_INIT(&widgets);

// portrait layout: canvas index, portrait start row, visible rows
// 0: status  rows   0..15  (16 visible)
// 1: logo    rows  16..83  (68, full)
// 2: middle  rows  84..151 (68, full: name + EKG)
// 3: layer   rows 152..159 (8 visible)
#define STATUS_ROWS 16
#define LAYER_ROWS 8

struct output_status_state {
    struct zmk_endpoint_instance selected_endpoint;
    int active_profile_index;
    bool active_profile_connected;
    bool active_profile_bonded;
    bool profiles_connected[NICEVIEW_PROFILE_COUNT];
    bool profiles_bonded[NICEVIEW_PROFILE_COUNT];
};

struct layer_status_state {
    zmk_keymap_layer_index_t index;
    const char *label;
};

struct position_event_state {
    bool pressed;
};

// ------------------------------------------------------------ ekg ----
#define EKG_W 64
#define EKG_X0 2
#define EKG_BASE_Y 23
#define EKG_TOP_Y 13
#define EKG_BOT_Y 31
#define EKG_TICK_MS 35 // matches the wired sweep pace

// same wave as the wired build, and the same MONITOR SWEEP rendering:
// the trace stays put while the write head marches across with an
// erase gap ahead of it (bedside-monitor style, not strip-chart)
static const int8_t ekg_wave[] = {
    0, 1, 2, 1, 0, 0,     // P
    -2, 7, -4, -1, 0,     // QRS
    0, 1, 2, 2, 1, 0,     // T
};
static int8_t ekg_buf[EKG_W];
static uint8_t ekg_head = 0;
static bool ekg_gap = false;    // hidden when flat, so idle is unbroken
static int8_t ekg_wpos = -1;    // -1 = flat, else index into ekg_wave
static bool ekg_pending = false;
static lv_timer_t *ekg_timer = NULL;

static void ekg_trigger(void) {
    if (ekg_wpos < 0) {
        ekg_wpos = 0;
    } else {
        ekg_pending = true; // mid-beat: queue exactly one more
    }
    if (ekg_timer != NULL) {
        lv_timer_resume(ekg_timer);
    }
}

static bool ekg_step(void) { // returns false when fully drained
    int8_t s = 0;
    if (ekg_wpos >= 0) {
        s = ekg_wave[ekg_wpos++];
        if (ekg_wpos >= (int8_t)(sizeof ekg_wave)) {
            ekg_wpos = ekg_pending ? 0 : -1;
            ekg_pending = false;
        }
    }
    ekg_buf[ekg_head] = s;
    ekg_head = (ekg_head + 1) % EKG_W;

    if (ekg_wpos >= 0) {
        return true;
    }
    for (int i = 0; i < EKG_W; i++) {
        if (ekg_buf[i] != 0) {
            return true;
        }
    }
    return false;
}

// -------------------------------------------------------- drawing ----
static void draw_status_row(lv_obj_t *widget, const struct status_state *state) {
    lv_obj_t *canvas = lv_obj_get_child(widget, 0);

    lv_draw_label_dsc_t sym_dsc;
    init_label_dsc(&sym_dsc, LVGL_FOREGROUND, &lv_font_montserrat_14, LV_TEXT_ALIGN_RIGHT);

    lv_canvas_fill_bg(canvas, LVGL_BACKGROUND, LV_OPA_COVER);

    // Full-size canvas at the portrait top; the logo canvas is created
    // after this one and layers over everything from row 40, so only
    // the top band shows. Small top margin, then battery row, then a
    // breath, then the profile circles.
    const int oy = 2;

    // battery, stock style, left
    lv_draw_rect_dsc_t rect_black_dsc;
    init_rect_dsc(&rect_black_dsc, LVGL_BACKGROUND);
    lv_draw_rect_dsc_t rect_white_dsc;
    init_rect_dsc(&rect_white_dsc, LVGL_FOREGROUND);
    canvas_draw_rect(canvas, 0, oy + 2, 29, 12, &rect_white_dsc);
    canvas_draw_rect(canvas, 1, oy + 3, 27, 10, &rect_black_dsc);
    canvas_draw_rect(canvas, 2, oy + 4, (state->battery + 2) / 4, 8, &rect_white_dsc);
    canvas_draw_rect(canvas, 30, oy + 5, 3, 6, &rect_white_dsc);
    canvas_draw_rect(canvas, 31, oy + 6, 1, 4, &rect_black_dsc);
    if (state->charging) {
        lv_draw_image_dsc_t img_dsc;
        lv_draw_image_dsc_init(&img_dsc);
        LV_IMG_DECLARE(bolt);
        canvas_draw_img(canvas, 9, oy - 1, &bolt, &img_dsc);
    }

    // output symbol right
    char out[8] = {};
    switch (state->selected_endpoint.transport) {
    case ZMK_TRANSPORT_USB:
        strcat(out, LV_SYMBOL_USB);
        break;
    case ZMK_TRANSPORT_BLE:
        if (state->active_profile_bonded) {
            strcat(out, state->active_profile_connected ? LV_SYMBOL_WIFI : LV_SYMBOL_CLOSE);
        } else {
            strcat(out, LV_SYMBOL_SETTINGS);
        }
        break;
    default:
        break;
    }
    canvas_draw_text(canvas, 44, oy, 24, &sym_dsc, out);

    // profile row: five circles. Ring = a device is paired to this
    // slot, filled disc = active slot, bare digit = empty slot. (The
    // stock dashed connected/bonded distinction reads as broken pixels
    // at this scale; the top-right icon already reports the active
    // profile's link state.) One arc per canvas_draw_arc call = one
    // draw task per layer, pool-safe.
    lv_draw_arc_dsc_t arc_dsc;
    init_arc_dsc(&arc_dsc, LVGL_FOREGROUND, 1);
    lv_draw_arc_dsc_t arc_dsc_filled;
    init_arc_dsc(&arc_dsc_filled, LVGL_FOREGROUND, 5); // width == radius = solid disc
    lv_draw_label_dsc_t digit_dsc;
    init_label_dsc(&digit_dsc, LVGL_FOREGROUND, &lv_font_unscii_8, LV_TEXT_ALIGN_CENTER);
    lv_draw_label_dsc_t digit_dsc_bg;
    init_label_dsc(&digit_dsc_bg, LVGL_BACKGROUND, &lv_font_unscii_8, LV_TEXT_ALIGN_CENTER);

    const int cy = oy + 26;
    for (int i = 0; i < NICEVIEW_PROFILE_COUNT; i++) {
        const int cx = 8 + 13 * i;
        bool selected = (i == state->active_profile_index);

        if (state->profiles_connected[i] || state->profiles_bonded[i]) {
            canvas_draw_arc(canvas, cx, cy, 6, 0, 360, &arc_dsc);
        }
        if (selected) {
            canvas_draw_arc(canvas, cx, cy, 5, 0, 359, &arc_dsc_filled);
        }
        char d[2] = {(char)('1' + i), 0};
        canvas_draw_text(canvas, cx - 4, cy - 4, 8,
                         (selected ? &digit_dsc_bg : &digit_dsc), d);
    }

    rotate_canvas(canvas);
}

static void draw_logo(lv_obj_t *widget) {
    lv_obj_t *canvas = lv_obj_get_child(widget, 1);

    lv_canvas_fill_bg(canvas, LVGL_BACKGROUND, LV_OPA_COVER);
    for (int r = 0; r < NV_LOGO_H; r++) {
        for (int c = 0; c < NV_LOGO_W; c++) {
            if (nv_logo[r * NV_LOGO_STRIDE + (c >> 3)] & (1 << (c & 7))) {
                lv_canvas_set_px(canvas, c + 2, r + 1, LVGL_FOREGROUND, LV_OPA_COVER);
            }
        }
    }
    rotate_canvas(canvas);
}

static void draw_middle(lv_obj_t *widget, const struct status_state *state) {
    lv_obj_t *canvas = lv_obj_get_child(widget, 2);

    lv_draw_label_dsc_t name_dsc;
    init_label_dsc(&name_dsc, LVGL_FOREGROUND, &lv_font_unscii_8, LV_TEXT_ALIGN_CENTER);

    lv_canvas_fill_bg(canvas, LVGL_BACKGROUND, LV_OPA_COVER);

    canvas_draw_text(canvas, 0, 2, CANVAS_SIZE, &name_dsc, "16RIBS");

    // ekg trace, monitor sweep: buf index == screen column; skip the
    // two columns ahead of the write head (the erase gap) while the
    // animation runs. Direct pixel runs (see the mem-pool rule up top).
    for (int i = 0; i < EKG_W; i++) {
        if (ekg_gap && ((i - (int)ekg_head + EKG_W) % EKG_W) < 2) {
            continue; // inside the erase gap
        }
        int y = EKG_BASE_Y - ekg_buf[i];
        if (y < EKG_TOP_Y) {
            y = EKG_TOP_Y;
        }
        if (y > EKG_BOT_Y) {
            y = EKG_BOT_Y;
        }
        int a = y, b = y;
        int pi = (i + EKG_W - 1) % EKG_W;
        bool connect = (i != 0); // never across the screen edge
        if (connect && ekg_gap && ((pi - (int)ekg_head + EKG_W) % EKG_W) < 2) {
            connect = false; // neighbour is inside the gap
        }
        if (connect) {
            int py = EKG_BASE_Y - ekg_buf[pi];
            if (py < EKG_TOP_Y) {
                py = EKG_TOP_Y;
            }
            if (py > EKG_BOT_Y) {
                py = EKG_BOT_Y;
            }
            a = py < y ? py : y;
            b = py < y ? y : py;
        }
        for (int v = a; v <= b; v++) {
            lv_canvas_set_px(canvas, EKG_X0 + i, v, LVGL_FOREGROUND, LV_OPA_COVER);
        }
    }

    rotate_canvas(canvas);
}

static void draw_bottom(lv_obj_t *widget, const struct status_state *state) {
    lv_obj_t *canvas = lv_obj_get_child(widget, 3);

    lv_draw_label_dsc_t label_dsc;
    init_label_dsc(&label_dsc, LVGL_FOREGROUND, &lv_font_unscii_8, LV_TEXT_ALIGN_CENTER);

    lv_canvas_fill_bg(canvas, LVGL_BACKGROUND, LV_OPA_COVER);

    // canvas hangs off the left screen edge; upright rows 0..7 survive
    char text[12] = {};
    if (state->layer_label == NULL || strlen(state->layer_label) == 0) {
        snprintf(text, sizeof(text), "L%i", state->layer_index);
    } else {
        for (int i = 0; i < (int)sizeof(text) - 1 && state->layer_label[i]; i++) {
            text[i] = toupper((unsigned char)state->layer_label[i]);
        }
    }
    canvas_draw_text(canvas, 0, 0, CANVAS_SIZE, &label_dsc, text);

    rotate_canvas(canvas);
}

// ------------------------------------------------- event plumbing ----
static void ekg_tick_cb(lv_timer_t *timer) {
    bool alive = ekg_step();
    ekg_gap = alive; // close the gap on the final flat frame
    struct zmk_widget_status *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) { draw_middle(widget->obj, &widget->state); }
    if (!alive) {
        lv_timer_pause(timer); // flat and quiet: sleep until a keypress
    }
}

static void position_update_cb(struct position_event_state state) {
    if (state.pressed) {
        ekg_trigger();
    }
}

static struct position_event_state position_get_state(const zmk_event_t *eh) {
    const struct zmk_position_state_changed *ev = as_zmk_position_state_changed(eh);
    return (struct position_event_state){.pressed = (ev != NULL) && ev->state};
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_ekg_beat, struct position_event_state, position_update_cb,
                            position_get_state)
ZMK_SUBSCRIPTION(widget_ekg_beat, zmk_position_state_changed);

struct battery_state {
    uint8_t level;
    bool usb_present;
};

static void set_battery_status(struct zmk_widget_status *widget, struct battery_state state) {
#if IS_ENABLED(CONFIG_USB_DEVICE_STACK)
    widget->state.charging = state.usb_present;
#endif
    widget->state.battery = state.level;
    draw_status_row(widget->obj, &widget->state);
}

static void battery_status_update_cb(struct battery_state state) {
    struct zmk_widget_status *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) { set_battery_status(widget, state); }
}

static struct battery_state battery_status_get_state(const zmk_event_t *eh) {
    const struct zmk_battery_state_changed *ev = as_zmk_battery_state_changed(eh);
    return (struct battery_state){
        .level = (ev != NULL) ? ev->state_of_charge : zmk_battery_state_of_charge(),
#if IS_ENABLED(CONFIG_USB_DEVICE_STACK)
        .usb_present = zmk_usb_is_powered(),
#endif
    };
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_battery_status, struct battery_state, battery_status_update_cb,
                            battery_status_get_state)
ZMK_SUBSCRIPTION(widget_battery_status, zmk_battery_state_changed);
#if IS_ENABLED(CONFIG_USB_DEVICE_STACK)
ZMK_SUBSCRIPTION(widget_battery_status, zmk_usb_conn_state_changed);
#endif

static void set_output_status(struct zmk_widget_status *widget,
                              const struct output_status_state *state) {
    widget->state.selected_endpoint = state->selected_endpoint;
    widget->state.active_profile_index = state->active_profile_index;
    widget->state.active_profile_connected = state->active_profile_connected;
    widget->state.active_profile_bonded = state->active_profile_bonded;
    for (int i = 0; i < NICEVIEW_PROFILE_COUNT; ++i) {
        widget->state.profiles_connected[i] = state->profiles_connected[i];
        widget->state.profiles_bonded[i] = state->profiles_bonded[i];
    }
    draw_status_row(widget->obj, &widget->state);
}

static void output_status_update_cb(struct output_status_state state) {
    struct zmk_widget_status *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) { set_output_status(widget, &state); }
}

static struct output_status_state output_status_get_state(const zmk_event_t *_eh) {
    struct output_status_state state = {
        .selected_endpoint = zmk_endpoint_get_selected(),
        .active_profile_index = zmk_ble_active_profile_index(),
        .active_profile_connected = zmk_ble_active_profile_is_connected(),
        .active_profile_bonded = !zmk_ble_active_profile_is_open(),
    };
    for (int i = 0; i < MIN(NICEVIEW_PROFILE_COUNT, ZMK_BLE_PROFILE_COUNT); ++i) {
        state.profiles_connected[i] = zmk_ble_profile_is_connected(i);
        state.profiles_bonded[i] = !zmk_ble_profile_is_open(i);
    }
    return state;
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_output_status, struct output_status_state,
                            output_status_update_cb, output_status_get_state)
ZMK_SUBSCRIPTION(widget_output_status, zmk_endpoint_changed);
#if IS_ENABLED(CONFIG_USB_DEVICE_STACK)
ZMK_SUBSCRIPTION(widget_output_status, zmk_usb_conn_state_changed);
#endif
#if defined(CONFIG_ZMK_BLE)
ZMK_SUBSCRIPTION(widget_output_status, zmk_ble_active_profile_changed);
#endif

static void set_layer_status(struct zmk_widget_status *widget, struct layer_status_state state) {
    widget->state.layer_index = state.index;
    widget->state.layer_label = state.label;
    draw_bottom(widget->obj, &widget->state);
}

static void layer_status_update_cb(struct layer_status_state state) {
    struct zmk_widget_status *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) { set_layer_status(widget, state); }
}

static struct layer_status_state layer_status_get_state(const zmk_event_t *eh) {
    zmk_keymap_layer_index_t index = zmk_keymap_highest_layer_active();
    return (struct layer_status_state){
        .index = index, .label = zmk_keymap_layer_name(zmk_keymap_layer_index_to_id(index))};
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_layer_status, struct layer_status_state, layer_status_update_cb,
                            layer_status_get_state)
ZMK_SUBSCRIPTION(widget_layer_status, zmk_layer_state_changed);

// ----------------------------------------------------------- init ----
int zmk_widget_status_init(struct zmk_widget_status *widget, lv_obj_t *parent) {
    widget->obj = lv_obj_create(parent);
    lv_obj_set_size(widget->obj, 160, 68);

    // portrait row P -> landscape x offset (92 - P); see file header
    // full-size canvases, stock-style: the parent clips off-screen
    // parts, and later canvases layer over earlier ones
    lv_obj_t *status = lv_canvas_create(widget->obj);
    lv_canvas_set_buffer(status, widget->cbuf, CANVAS_SIZE, CANVAS_SIZE, CANVAS_COLOR_FORMAT);
    lv_obj_align(status, LV_ALIGN_TOP_LEFT, 92, 0); // portrait 0..67; logo covers 16+

    lv_obj_t *logo = lv_canvas_create(widget->obj);
    lv_canvas_set_buffer(logo, widget->cbuf2, CANVAS_SIZE, CANVAS_SIZE, CANVAS_COLOR_FORMAT);
    lv_obj_align(logo, LV_ALIGN_TOP_LEFT, 92 - 44, 0); // portrait 44..111 - identity group centered between status and layer

    lv_obj_t *middle = lv_canvas_create(widget->obj);
    lv_canvas_set_buffer(middle, widget->cbuf3, CANVAS_SIZE, CANVAS_SIZE, CANVAS_COLOR_FORMAT);
    lv_obj_align(middle, LV_ALIGN_TOP_LEFT, 92 - 112, 0); // portrait 112..159

    lv_obj_t *bottom = lv_canvas_create(widget->obj);
    lv_canvas_set_buffer(bottom, widget->cbuf4, CANVAS_SIZE, CANVAS_SIZE, CANVAS_COLOR_FORMAT);
    lv_obj_align(bottom, LV_ALIGN_TOP_LEFT, -56, 0); // portrait 148..159: 4px under the text

    sys_slist_append(&widgets, &widget->node);

    draw_logo(widget->obj);
    draw_middle(widget->obj, &widget->state); // name + flatline at boot

    ekg_timer = lv_timer_create(ekg_tick_cb, EKG_TICK_MS, NULL);
    lv_timer_pause(ekg_timer); // flatline until the first keypress

    widget_battery_status_init();
    widget_output_status_init();
    widget_layer_status_init();
    widget_ekg_beat_init();

    return 0;
}

lv_obj_t *zmk_widget_status_obj(struct zmk_widget_status *widget) { return widget->obj; }
