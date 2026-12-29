#include <assert.h>
#include "keebnerd/trackball_mode.h"

int main(void) {
    /* Legacy fixed-index selector tests */
    assert(keebnerd_trackball_select(1, 5, 6) == KEEB_TRACKBALL_POINTER);
    assert(keebnerd_trackball_select(1u << 5, 5, 6) == KEEB_TRACKBALL_SCROLL);
    assert(keebnerd_trackball_select(1u << 6, 5, 6) == KEEB_TRACKBALL_SNIP);
    assert(keebnerd_trackball_select((1u << 5) | (1u << 6), 5, 6) == KEEB_TRACKBALL_SNIP);
    assert(keebnerd_trackball_select((1u << 5) | (1u << 6), 6, 5) == KEEB_TRACKBALL_SCROLL);
    assert(!keebnerd_trackball_layers_valid(5, 5));
    assert(!keebnerd_trackball_layers_valid(32, 6));
    assert(keebnerd_trackball_select(UINT32_MAX, 32, 6) == KEEB_TRACKBALL_POINTER);

    /* Optional resolved-index selector tests (disabled = -1, reordered layers, equal guard) */
    assert(keebnerd_trackball_select_opt(false, -1, false, -1) == KEEB_TRACKBALL_POINTER);
    assert(keebnerd_trackball_select_opt(true, 5, false, -1) == KEEB_TRACKBALL_SCROLL);
    assert(keebnerd_trackball_select_opt(false, -1, true, 6) == KEEB_TRACKBALL_SNIP);
    assert(keebnerd_trackball_select_opt(true, 5, true, 5) == KEEB_TRACKBALL_POINTER);
    assert(keebnerd_trackball_select_opt(true, 2, true, 5) == KEEB_TRACKBALL_SNIP);
    assert(keebnerd_trackball_select_opt(true, 6, true, 3) == KEEB_TRACKBALL_SCROLL);
    assert(keebnerd_trackball_select_opt(true, -1, true, 3) == KEEB_TRACKBALL_SNIP);

    /* Remainder-preserving 64-bit scaler tests */
    int32_t rem = 0;
    assert(keebnerd_trackball_scale(1, 1, 2, &rem) == 0 && rem == 1);
    assert(keebnerd_trackball_scale(1, 1, 2, &rem) == 1 && rem == 0);
    assert(keebnerd_trackball_scale(-1, 1, 2, &rem) == 0 && rem == -1);
    assert(keebnerd_trackball_scale(-1, 1, 2, &rem) == -1 && rem == 0);
    assert(keebnerd_trackball_scale(100, 1000, 1, &rem) == INT16_MAX && rem == 0);
    assert(keebnerd_trackball_scale(-100, 1000, 1, &rem) == INT16_MIN && rem == 0);
    assert(keebnerd_trackball_scale(5, 0, 2, &rem) == 0);
    assert(keebnerd_trackball_scale(5, 1, 0, &rem) == 0);
    return 0;
}
