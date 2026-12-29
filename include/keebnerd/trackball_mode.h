#pragma once
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>

/* Layer arguments are current layer indices, not persistent ZMK layer IDs. */
enum keebnerd_trackball_mode { KEEB_TRACKBALL_POINTER, KEEB_TRACKBALL_SCROLL, KEEB_TRACKBALL_SNIP };

static inline bool keebnerd_trackball_layers_valid(uint8_t scroll, uint8_t snip) {
    return scroll < 32 && snip < 32 && scroll != snip;
}

static inline enum keebnerd_trackball_mode
keebnerd_trackball_select(uint32_t active, uint8_t scroll, uint8_t snip) {
    if (!keebnerd_trackball_layers_valid(scroll, snip)) return KEEB_TRACKBALL_POINTER;
    bool s = (active & (UINT32_C(1) << scroll)) != 0;
    bool n = (active & (UINT32_C(1) << snip)) != 0;
    if (s && n) return scroll > snip ? KEEB_TRACKBALL_SCROLL : KEEB_TRACKBALL_SNIP;
    if (s) return KEEB_TRACKBALL_SCROLL;
    if (n) return KEEB_TRACKBALL_SNIP;
    return KEEB_TRACKBALL_POINTER;
}

/*
 * Optional-mode selector working on resolved current layer indices.
 * Pass idx < 0 when a mode is disabled (-1) or its saved layer ID no longer exists.
 * If both resolve to the same index, defensively fall back to POINTER.
 * If both modes are active on distinct layers, the higher current layer index wins.
 */
static inline enum keebnerd_trackball_mode
keebnerd_trackball_select_opt(bool scroll_active, int scroll_idx, bool snip_active, int snip_idx) {
    if (scroll_idx >= 0 && snip_idx >= 0 && scroll_idx == snip_idx) {
        return KEEB_TRACKBALL_POINTER;
    }
    bool s = scroll_idx >= 0 && scroll_active;
    bool n = snip_idx >= 0 && snip_active;
    if (s && n) {
        return scroll_idx > snip_idx ? KEEB_TRACKBALL_SCROLL : KEEB_TRACKBALL_SNIP;
    }
    if (s) {
        return KEEB_TRACKBALL_SCROLL;
    }
    if (n) {
        return KEEB_TRACKBALL_SNIP;
    }
    return KEEB_TRACKBALL_POINTER;
}

/* 64-bit remainder-preserving integer scaler clamped to int16_t. */
static inline int16_t keebnerd_trackball_scale(int32_t value, int32_t mult, int32_t div,
                                               int32_t *rem) {
    if (mult <= 0 || div <= 0) {
        return 0;
    }
    int64_t total = (int64_t)value * (int64_t)mult + (rem ? (int64_t)(*rem) : 0);
    int64_t scaled = total / (int64_t)div;
    int64_t next_rem = total - scaled * (int64_t)div;
    if (scaled > INT16_MAX) {
        scaled = INT16_MAX;
        next_rem = 0;
    } else if (scaled < INT16_MIN) {
        scaled = INT16_MIN;
        next_rem = 0;
    }
    if (rem) {
        *rem = (int32_t)next_rem;
    }
    return (int16_t)scaled;
}
