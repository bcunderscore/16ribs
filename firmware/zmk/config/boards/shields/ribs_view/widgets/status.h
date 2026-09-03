/*
 * Copyright (c) 2026 Bryce Campbell
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <lvgl.h>
#include <zephyr/kernel.h>
#include "util.h"

struct zmk_widget_status {
    sys_snode_t node;
    lv_obj_t *obj;
    uint8_t cbuf[CANVAS_BUF_SIZE];  // status row (battery + output)
    uint8_t cbuf2[CANVAS_BUF_SIZE]; // ribcage logo
    uint8_t cbuf3[CANVAS_BUF_SIZE]; // name + EKG
    uint8_t cbuf4[CANVAS_BUF_SIZE]; // layer
    struct status_state state;
};

int zmk_widget_status_init(struct zmk_widget_status *widget, lv_obj_t *parent);
lv_obj_t *zmk_widget_status_obj(struct zmk_widget_status *widget);
