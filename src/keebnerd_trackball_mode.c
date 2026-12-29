/*
 * Copyright (c) 2026 KeebNERD
 * SPDX-License-Identifier: MIT
 */

#define DT_DRV_COMPAT keebnerd_input_processor_tb_mode

#include <string.h>
#include <zephyr/device.h>
#include <zephyr/input/input.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/spinlock.h>

#include <cormoran/zmk/custom_settings.h>
#include <drivers/input_processor.h>
#include <zmk/event_manager.h>
#include <zmk/keymap.h>

#include "keebnerd/trackball_mode.h"

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#define KEEBNERD_TB_SUBSYSTEM_ID "keebnerd_tb"

#if IS_ENABLED(CONFIG_ZMK_STUDIO_RPC)
#include <zmk/studio/custom.h>

static struct zmk_rpc_custom_subsystem_meta keebnerd_tb_meta = {
    ZMK_RPC_CUSTOM_SUBSYSTEM_UI_URLS(),
    .security = ZMK_STUDIO_RPC_HANDLER_UNSECURED,
};

static bool keebnerd_tb_handle_request(const zmk_custom_CallRequest *req, pb_callback_t *res) {
    ARG_UNUSED(req);
    ARG_UNUSED(res);
    return false;
}

ZMK_RPC_CUSTOM_SUBSYSTEM(keebnerd_tb, &keebnerd_tb_meta, keebnerd_tb_handle_request);
#endif

/*
 * Persisted runtime settings under subsystem "keebnerd_tb".
 * Layer IDs are ZMK persistent layer IDs (-1 disables the mode).
 * Defaults preserve Keyball DYA 1.0.2 behavior: Scroll on layer 5 at 1/2, Snip on layer 6 at 1/2.
 */
ZMK_CUSTOM_SETTING_DEFINE(
    keebnerd_tb_scroll_layer_id, KEEBNERD_TB_SUBSYSTEM_ID, "scroll_layer_id",
    ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, ZMK_CUSTOM_SETTING_VALUE_INT32(5),
    ZMK_CUSTOM_SETTING_CONFIDENTIALITY_RPC_PUBLIC, ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
    ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE, ZMK_CUSTOM_SETTING_RANGE_INT32(-1, 254));

ZMK_CUSTOM_SETTING_DEFINE(
    keebnerd_tb_snip_layer_id, KEEBNERD_TB_SUBSYSTEM_ID, "snip_layer_id",
    ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, ZMK_CUSTOM_SETTING_VALUE_INT32(6),
    ZMK_CUSTOM_SETTING_CONFIDENTIALITY_RPC_PUBLIC, ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
    ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE, ZMK_CUSTOM_SETTING_RANGE_INT32(-1, 254));

ZMK_CUSTOM_SETTING_DEFINE(
    keebnerd_tb_scroll_mult, KEEBNERD_TB_SUBSYSTEM_ID, "scroll_mult",
    ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, ZMK_CUSTOM_SETTING_VALUE_INT32(1),
    ZMK_CUSTOM_SETTING_CONFIDENTIALITY_RPC_PUBLIC, ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
    ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE, ZMK_CUSTOM_SETTING_RANGE_INT32(1, 1000));

ZMK_CUSTOM_SETTING_DEFINE(
    keebnerd_tb_scroll_div, KEEBNERD_TB_SUBSYSTEM_ID, "scroll_div",
    ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, ZMK_CUSTOM_SETTING_VALUE_INT32(2),
    ZMK_CUSTOM_SETTING_CONFIDENTIALITY_RPC_PUBLIC, ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
    ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE, ZMK_CUSTOM_SETTING_RANGE_INT32(1, 1000));

ZMK_CUSTOM_SETTING_DEFINE(
    keebnerd_tb_snip_mult, KEEBNERD_TB_SUBSYSTEM_ID, "snip_mult",
    ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, ZMK_CUSTOM_SETTING_VALUE_INT32(1),
    ZMK_CUSTOM_SETTING_CONFIDENTIALITY_RPC_PUBLIC, ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
    ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE, ZMK_CUSTOM_SETTING_RANGE_INT32(1, 1000));

ZMK_CUSTOM_SETTING_DEFINE(
    keebnerd_tb_snip_div, KEEBNERD_TB_SUBSYSTEM_ID, "snip_div",
    ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, ZMK_CUSTOM_SETTING_VALUE_INT32(2),
    ZMK_CUSTOM_SETTING_CONFIDENTIALITY_RPC_PUBLIC, ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
    ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE, ZMK_CUSTOM_SETTING_RANGE_INT32(1, 1000));

struct keebnerd_tb_cfg {
    int32_t scroll_layer_id;
    int32_t snip_layer_id;
    int32_t scroll_mult;
    int32_t scroll_div;
    int32_t snip_mult;
    int32_t snip_div;
};

struct keebnerd_tb_rem {
    int32_t x;
    int32_t y;
    enum keebnerd_trackball_mode last_mode;
};

static struct k_spinlock tb_lock;
static struct keebnerd_tb_cfg tb_cfg = {
    .scroll_layer_id = 5,
    .snip_layer_id = 6,
    .scroll_mult = 1,
    .scroll_div = 2,
    .snip_mult = 1,
    .snip_div = 2,
};
static struct keebnerd_tb_rem tb_rem[CONFIG_KEEBNERD_TRACKBALL_MODE_MAX_DEVICES];

static int32_t read_int32_or(const struct zmk_custom_setting *setting, int32_t fallback) {
    struct zmk_custom_setting_value val;
    if (zmk_custom_setting_read(setting, &val) == 0 &&
        val.type == ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32) {
        return val.int32_value;
    }
    return fallback;
}

static void keebnerd_tb_refresh_cfg(void) {
    struct keebnerd_tb_cfg next = {
        .scroll_layer_id = read_int32_or(&keebnerd_tb_scroll_layer_id, 5),
        .snip_layer_id = read_int32_or(&keebnerd_tb_snip_layer_id, 6),
        .scroll_mult = read_int32_or(&keebnerd_tb_scroll_mult, 1),
        .scroll_div = read_int32_or(&keebnerd_tb_scroll_div, 2),
        .snip_mult = read_int32_or(&keebnerd_tb_snip_mult, 1),
        .snip_div = read_int32_or(&keebnerd_tb_snip_div, 2),
    };
    if (next.scroll_mult < 1) {
        next.scroll_mult = 1;
    }
    if (next.scroll_div < 1) {
        next.scroll_div = 1;
    }
    if (next.snip_mult < 1) {
        next.snip_mult = 1;
    }
    if (next.snip_div < 1) {
        next.snip_div = 1;
    }

    k_spinlock_key_t key = k_spin_lock(&tb_lock);
    tb_cfg = next;
    k_spin_unlock(&tb_lock, key);
}

static int keebnerd_tb_settings_listener(const zmk_event_t *eh) {
    const struct zmk_custom_setting_changed *changed = as_zmk_custom_setting_changed(eh);
    if (changed != NULL) {
        if (changed->setting == NULL || changed->setting->custom_subsystem_id == NULL ||
            strcmp(changed->setting->custom_subsystem_id, KEEBNERD_TB_SUBSYSTEM_ID) != 0) {
            return ZMK_EV_EVENT_BUBBLE;
        }
    }
    keebnerd_tb_refresh_cfg();
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(keebnerd_tb_mode_settings, keebnerd_tb_settings_listener);
ZMK_SUBSCRIPTION(keebnerd_tb_mode_settings, zmk_custom_settings_initialized);
ZMK_SUBSCRIPTION(keebnerd_tb_mode_settings, zmk_custom_setting_changed);

static int find_layer_index_by_id(int32_t layer_id) {
    if (layer_id < 0 || layer_id >= ZMK_KEYMAP_LAYER_ID_INVAL) {
        return -1;
    }
    zmk_keymap_layer_id_t target = (zmk_keymap_layer_id_t)layer_id;
    for (zmk_keymap_layer_index_t idx = 0; idx < ZMK_KEYMAP_LAYERS_LEN; idx++) {
        if (zmk_keymap_layer_index_to_id(idx) == target) {
            return (int)idx;
        }
    }
    return -1;
}

static int keebnerd_tb_mode_handle_event(const struct device *dev, struct input_event *event,
                                         uint32_t param1, uint32_t param2,
                                         struct zmk_input_processor_state *state) {
    ARG_UNUSED(dev);
    ARG_UNUSED(param1);
    ARG_UNUSED(param2);

    if (event->type != INPUT_EV_REL ||
        (event->code != INPUT_REL_X && event->code != INPUT_REL_Y)) {
        return ZMK_INPUT_PROC_CONTINUE;
    }

    struct keebnerd_tb_cfg cfg;
    k_spinlock_key_t key = k_spin_lock(&tb_lock);
    cfg = tb_cfg;
    k_spin_unlock(&tb_lock, key);

    /* Resolve stable layer IDs dynamically against the current layer order. */
    int scroll_idx = find_layer_index_by_id(cfg.scroll_layer_id);
    int snip_idx = find_layer_index_by_id(cfg.snip_layer_id);
    bool scroll_active = scroll_idx >= 0 && zmk_keymap_layer_active((zmk_keymap_layer_id_t)cfg.scroll_layer_id);
    bool snip_active = snip_idx >= 0 && zmk_keymap_layer_active((zmk_keymap_layer_id_t)cfg.snip_layer_id);

    enum keebnerd_trackball_mode mode =
        keebnerd_trackball_select_opt(scroll_active, scroll_idx, snip_active, snip_idx);

    uint8_t dev_idx = state ? (state->input_device_index % CONFIG_KEEBNERD_TRACKBALL_MODE_MAX_DEVICES) : 0;
    struct keebnerd_tb_rem *rem = &tb_rem[dev_idx];
    if (rem->last_mode != mode) {
        rem->x = 0;
        rem->y = 0;
        rem->last_mode = mode;
    }

    if (mode == KEEB_TRACKBALL_POINTER) {
        return ZMK_INPUT_PROC_CONTINUE;
    }

    int32_t *axis_rem = (event->code == INPUT_REL_X) ? &rem->x : &rem->y;
    int32_t mult = (mode == KEEB_TRACKBALL_SCROLL) ? cfg.scroll_mult : cfg.snip_mult;
    int32_t div = (mode == KEEB_TRACKBALL_SCROLL) ? cfg.scroll_div : cfg.snip_div;

    int16_t scaled = keebnerd_trackball_scale(event->value, mult, div, axis_rem);
    if (scaled == 0) {
        event->value = 0;
        return ZMK_INPUT_PROC_STOP;
    }

    event->value = scaled;
    if (mode == KEEB_TRACKBALL_SCROLL) {
        event->code = (event->code == INPUT_REL_X) ? INPUT_REL_HWHEEL : INPUT_REL_WHEEL;
    }
    return ZMK_INPUT_PROC_CONTINUE;
}

static const struct zmk_input_processor_driver_api keebnerd_tb_mode_api = {
    .handle_event = keebnerd_tb_mode_handle_event,
};

#define KEEBNERD_TB_MODE_INST(n)                                                                   \
    DEVICE_DT_INST_DEFINE(n, NULL, NULL, NULL, NULL, POST_KERNEL,                                  \
                          CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &keebnerd_tb_mode_api);

DT_INST_FOREACH_STATUS_OKAY(KEEBNERD_TB_MODE_INST)
