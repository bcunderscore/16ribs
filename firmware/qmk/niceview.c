// Copyright 2026 Bryce Campbell
// SPDX-License-Identifier: GPL-2.0-or-later
//
// nice!view (Sharp LS011B7DH03 160x68 memory LCD) driver for the wired
// RP2040 build. The board's display SPI lands on GP0/GP2/GP3 with
// MOSI/SCK crossed relative to the RP2040's hardware SPI mux, and QMK
// has no Sharp memory-LCD driver anyway - so this bit-bangs the whole
// protocol. The LCD maxes out around 1.1 MHz; the delay loop keeps the
// bitbang comfortably under that.
//
// Sharp protocol notes: CS is ACTIVE HIGH. Bytes go LSB-first. A write
// frame is: CS high, command byte (0x80 write | vcom bit 0x40), then per
// line: 1-based line address byte, 20 data bytes (bit = pixel, 1=white,
// first-sent bit is the leftmost pixel), 8 trailer bits; frame ends with
// 8 more trailer bits. VCOM must alternate ~1 Hz to prevent DC bias.

#include QMK_KEYBOARD_H
#include "nv_logo.h"
#include "nv_font8.h"
#include "nv_usb_icon.h"

#define NV_CS GP0
#define NV_MOSI GP2
#define NV_SCK GP3

#define NV_W 160
#define NV_H 68
#define NV_STRIDE (NV_W / 8)

// The module mounts PORTRAIT on this board (long axis north-south), so
// the UI draws in a rotated 68x160 space; nv_pixel() maps UI (u right,
// v down) onto native panel coordinates. If a build shows the screen
// upside down, define NV_ROT180.
#define NV_UI_W NV_H
#define NV_UI_H NV_W

// Dark mode: comment out for black-on-white
#define NV_INVERT

static uint8_t  nv_fb[NV_H][NV_STRIDE];
static bool     nv_present = false;
static bool     nv_vcom = false;
static bool     nv_dirty = false;
static uint8_t  nv_dirty_y0 = 0, nv_dirty_y1 = NV_H - 1;
static uint16_t nv_timer = 0;

static inline void nv_delay(void) {
    // ~500ns half-period -> ~0.8-1 MHz bit clock, under the LS011's max.
    for (volatile uint8_t i = 0; i < 15; i++) {
        __asm__ volatile("nop");
    }
}

static void nv_send_byte(uint8_t v) {   // LSB first
    for (uint8_t i = 0; i < 8; i++) {
        gpio_write_pin(NV_MOSI, v & 1);
        nv_delay();
        gpio_write_pin_high(NV_SCK);
        nv_delay();
        gpio_write_pin_low(NV_SCK);
        v >>= 1;
    }
}

static void nv_frame_begin(uint8_t cmd) {
    gpio_write_pin_high(NV_CS);
    wait_us(6);   // datasheet CS setup time before the first clock
    // LSB-first wire order means command bits live at the LOW end of the
    // byte: write=0x01, vcom=0x02, clear=0x04 (the first bits clocked
    // out).
    nv_send_byte(cmd | (nv_vcom ? 0x02 : 0x00));
}

static void nv_frame_end(void) {
    nv_send_byte(0x00);
    wait_us(2);   // CS hold time
    gpio_write_pin_low(NV_CS);
    wait_us(2);
}

static void nv_clear_screen(void) {
    nv_frame_begin(0x04);   // clear-all command
    nv_frame_end();
}

static void nv_flush(void) {
    nv_frame_begin(0x01);   // write lines (only the dirty span)
    for (uint8_t y = nv_dirty_y0; y <= nv_dirty_y1 && y < NV_H; y++) {
        nv_send_byte(y + 1);            // 1-based line address
        for (uint8_t b = 0; b < NV_STRIDE; b++) {
            nv_send_byte(nv_fb[y][b]);
        }
        nv_send_byte(0x00);             // line trailer
    }
    nv_frame_end();
    nv_dirty = false;
    nv_dirty_y0 = NV_H;   // empty span until something draws
    nv_dirty_y1 = 0;
}

// --------------------------------------------------------- drawing ----
static void nv_mark(uint8_t y) {
    if (y < nv_dirty_y0) nv_dirty_y0 = y;
    if (y > nv_dirty_y1) nv_dirty_y1 = y;
    nv_dirty = true;
}

static void nv_fill(bool white) {
#ifdef NV_INVERT
    white = !white;
#endif
    memset(nv_fb, white ? 0xFF : 0x00, sizeof nv_fb);
    nv_mark(0);
    nv_mark(NV_H - 1);
}

static void nv_pixel_raw(uint8_t x, uint8_t y, bool ink) {
    if (x >= NV_W || y >= NV_H) return;
#ifdef NV_INVERT
    ink = !ink;
#endif
    uint8_t bit = 1 << (x & 7);         // first-sent (LSB) bit = leftmost
    if (ink) {
        nv_fb[y][x >> 3] &= ~bit;       // ink = black = 0
    } else {
        nv_fb[y][x >> 3] |= bit;
    }
    nv_mark(y);
}

static void nv_pixel(uint8_t u, uint8_t v, bool ink) {   // portrait UI space
    if (u >= NV_UI_W || v >= NV_UI_H) return;
#ifdef NV_ROT180
    u = NV_UI_W - 1 - u;
    v = NV_UI_H - 1 - v;
#endif
    nv_pixel_raw(NV_W - 1 - v, u, ink);
}

static void nv_logo_blit(uint8_t u0, uint8_t v0) {
    for (uint8_t r = 0; r < NV_LOGO_H; r++)
        for (uint8_t c = 0; c < NV_LOGO_W; c++)
            if (nv_logo[r * NV_LOGO_STRIDE + (c >> 3)] & (1 << (c & 7)))
                nv_pixel(u0 + c, v0 + r, true);
}

static void nv_rect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, bool ink) {
    for (uint8_t dy = 0; dy < h; dy++)
        for (uint8_t dx = 0; dx < w; dx++)
            nv_pixel(x + dx, y + dy, ink);
}

// unscii-8 (see nv_font8.h) - the same face the wireless build uses
static void nv_char8(char c, uint8_t x, uint8_t y) {
    const char *pos = NV_FONT8_CHARS;
    for (uint8_t i = 0; pos[i]; i++) {
        if (pos[i] != c) continue;
        for (uint8_t r = 0; r < 8; r++)
            for (uint8_t col = 0; col < 8; col++)
                if (nv_font8[i][r] & (0x80 >> col))
                    nv_pixel(x + col, y + r, true);
        return;
    }
}

static void nv_text8(const char *s, uint8_t x, uint8_t y) {
    for (; *s; s++) {
        nv_char8(*s, x, y);
        x += 8;
    }
}

static void nv_text8_centered(const char *s, uint8_t y) {
    uint8_t len = 0;
    for (const char *p = s; *p; p++) len++;
    nv_text8(s, (NV_UI_W - len * 8) / 2, y);
}

static const char *nv_layer_names[] = {"NUM", "FN", "SYS", "MAC"};

static void nv_draw_layer(void) {
    // repaint only the bottom layer band - still a partial flush
    nv_rect(0, 146, NV_UI_W, 10, false);   // clear the band
    uint8_t layer = get_highest_layer(layer_state);
    if (layer < 4) {
        nv_text8_centered(nv_layer_names[layer], 148);
    } else {
        char d[3] = {'L', (char)('0' + (layer % 10)), 0};
        nv_text8_centered(d, 148);
    }
}

// ------------------------------------------------------------ ekg ----
// The old divider line, alive: a monitor-style scrolling trace between
// the name and the layer zone. Flatline at rest; each keypress plays a
// PQRST complex under the ribs. The write head advances one column per
// tick with a 2-column erase gap ahead of it. In portrait, one UI column
// is one native panel line, so a tick's flush is ~3 lines (~70 bytes).
#define EKG_X0   2
#define EKG_W    64
#define EKG_TOP  113
#define EKG_BOT  131
#define EKG_BASE 123       // baseline v; wave offsets are up-positive
#define EKG_TICK_MS 35     // matches the wireless sweep pace

// R peaks at v87 - a clear 4px gap below the name text (ends v83)
static const int8_t ekg_wave[] = {
    0, 1, 2, 1, 0, 0,      // P
    -2, 7, -4, -1, 0,      // QRS
    0, 1, 2, 2, 1, 0,      // T
};
static uint8_t  ekg_head = 0;
static int8_t   ekg_prev = 0;
static int8_t   ekg_wpos = -1;      // -1 = flatline, else index into wave
static bool     ekg_pending = false;
static uint8_t  ekg_flat = 0;       // consecutive flat columns written
static bool     ekg_idle = false;   // drained: gap sealed, sweep parked
static uint16_t ekg_timer = 0;

static void ekg_trigger(void) {     // keypress = heartbeat
    ekg_idle = false;
    ekg_flat = 0;
    if (ekg_wpos < 0) ekg_wpos = 0;
    else ekg_pending = true;        // mid-beat: queue exactly one more
}

static void ekg_col_erase(uint8_t u) {
    for (uint8_t v = EKG_TOP; v <= EKG_BOT; v++) nv_pixel(u, v, false);
}

static void ekg_tick(void) {
    if (ekg_idle) return;           // flatline holds still (matches ZMK)
    ekg_col_erase(EKG_X0 + (ekg_head + 1) % EKG_W);   // the gap
    ekg_col_erase(EKG_X0 + (ekg_head + 2) % EKG_W);
    int8_t s = 0;
    if (ekg_wpos >= 0) {
        s = ekg_wave[ekg_wpos++];
        if (ekg_wpos >= (int8_t)(sizeof ekg_wave)) {
            ekg_wpos = ekg_pending ? 0 : -1;
            ekg_pending = false;
        }
    }
    // connect prev sample to this one so spikes stay unbroken
    uint8_t va = EKG_BASE - (ekg_prev > s ? ekg_prev : s);
    uint8_t vb = EKG_BASE - (ekg_prev < s ? ekg_prev : s);
    for (uint8_t v = va; v <= vb; v++) nv_pixel(EKG_X0 + ekg_head, v, true);
    ekg_prev = s;
    ekg_head = (ekg_head + 1) % EKG_W;

    // once a full sweep has written nothing but baseline, seal the
    // erase gap into an unbroken flatline and park the sweep - same
    // idle look and behaviour as the wireless build
    if (s == 0 && ekg_wpos < 0) {
        if (ekg_flat < EKG_W + 2) {
            ekg_flat++;
        } else {
            nv_pixel(EKG_X0 + ekg_head % EKG_W, EKG_BASE, true);
            nv_pixel(EKG_X0 + (ekg_head + 1) % EKG_W, EKG_BASE, true);
            ekg_idle = true;
        }
    } else {
        ekg_flat = 0;
    }
}

static void nv_usb_blit(uint8_t u0, uint8_t v0) {
    for (uint8_t r = 0; r < NV_USB_H; r++)
        for (uint8_t c = 0; c < NV_USB_W; c++)
            if (nv_usb_icon[r * NV_USB_STRIDE + (c >> 3)] & (0x80 >> (c & 7)))
                nv_pixel(u0 + c, v0 + r, true);
}

static void nv_draw_status(void) {
    nv_fill(true);
    // Same design language as the wireless glass - icon row, ribcage,
    // name, EKG, layer - but balanced for THIS board's content: no
    // battery/profile rows here, so the identity group centres in the
    // space between the icon row and the layer band.
    nv_usb_blit(48, 3);              // a wired board is always plugged in
    nv_logo_blit(2, 32);
    nv_text8_centered("16RIBS", 102);
    for (uint8_t u = EKG_X0; u < EKG_X0 + EKG_W; u++) {
        nv_pixel(u, EKG_BASE, true);   // flatline until the first key
    }
    nv_draw_layer();
}

// ------------------------------------------------------ qmk hooks ----
void keyboard_post_init_kb(void) {
    gpio_set_pin_output(NV_CS);
    gpio_set_pin_output(NV_MOSI);
    gpio_set_pin_output(NV_SCK);
    gpio_write_pin_low(NV_CS);
    gpio_write_pin_low(NV_SCK);
    gpio_write_pin_low(NV_MOSI);
    wait_ms(50);   // let the display's boost supply settle after power-on
    nv_clear_screen();
    nv_present = true;
    nv_draw_status();
    nv_flush();
    nv_timer = timer_read();
    ekg_timer = timer_read();
    keyboard_post_init_user();
}

bool process_record_kb(uint16_t keycode, keyrecord_t *record) {
    if (nv_present && record->event.pressed) {
        ekg_trigger();
    }
    return process_record_user(keycode, record);
}

layer_state_t layer_state_set_kb(layer_state_t state) {
    state = layer_state_set_user(state);
    if (nv_present) {
        layer_state = state;   // so the draw sees the new state
        nv_draw_layer();
        nv_flush();            // immediate - no waiting on housekeeping
    }
    return state;
}

void housekeeping_task_kb(void) {
    if (!nv_present) return;
    if (timer_elapsed(ekg_timer) > EKG_TICK_MS) {
        ekg_timer = timer_read();
        ekg_tick();
        nv_flush();   // tiny partial flush - the tick's ~3 columns
    }
    // VCOM at ~15 Hz like the wireless driver's 33ms interval; slower
    // toggles show as a faint background flash on the dark fill
    if (timer_elapsed(nv_timer) > 33) {
        nv_timer = timer_read();
        nv_vcom = !nv_vcom;
        if (nv_dirty) {
            nv_flush();          // flush carries the fresh vcom bit
        } else {
            nv_frame_begin(0x00);   // vcom-only maintenance frame
            nv_frame_end();
        }
    }
}
