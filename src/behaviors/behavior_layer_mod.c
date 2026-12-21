/*
 * Layer-mod behavior, replica of QMK's LM(layer, mod).
 *
 * While the key is held:
 *   - activates the given layer
 *   - holds the given modifier(s)
 * On release both are undone.
 *
 * Usage in a keymap:  LM(5,MOD_LGUI)   ->   &lm 5 MOD_LGUI
 */

#define DT_DRV_COMPAT zmk_behavior_layer_mod

#include <zephyr/device.h>
#include <zephyr/logging/log.h>

#include <drivers/behavior.h>
#include <zmk/behavior.h>
#include <zmk/events/keycode_state_changed.h>
#include <zmk/keymap.h>
#include <dt-bindings/zmk/hid_usage_pages.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

// Modifier bit i (MOD_LCTL=0x01 ... MOD_RGUI=0x80) maps to HID keyboard usage 0xE0 + i.
// Raising the same keycode event that &kp uses makes the modifier behave exactly like
// a normal LGUI key press, including the report the host receives (Start menu on tap).
static int raise_mods(zmk_mod_flags_t mods, bool pressed, int64_t timestamp) {
    int ret = 0;
    for (uint8_t i = 0; i < 8; i++) {
        if (!(mods & (1 << i))) {
            continue;
        }
        struct zmk_keycode_state_changed ev = {
            .usage_page = HID_USAGE_KEY,
            .keycode = 0xE0 + i,
            .implicit_modifiers = 0,
            .explicit_modifiers = 0,
            .state = pressed,
            .timestamp = timestamp,
        };
        int r = raise_zmk_keycode_state_changed(ev);
        if (r < 0) {
            ret = r;
        }
    }
    return ret;
}

static int on_layer_mod_pressed(struct zmk_behavior_binding *binding,
                                struct zmk_behavior_binding_event event) {
    const zmk_keymap_layer_id_t layer = binding->param1;
    const zmk_mod_flags_t mods = binding->param2;

    int ret = zmk_keymap_layer_activate(layer);
    if (ret < 0) {
        return ret;
    }

    ret = raise_mods(mods, true, event.timestamp);
    if (ret < 0) {
        zmk_keymap_layer_deactivate(layer);
        return ret;
    }

    return 0;
}

static int on_layer_mod_released(struct zmk_behavior_binding *binding,
                                 struct zmk_behavior_binding_event event) {
    const zmk_keymap_layer_id_t layer = binding->param1;
    const zmk_mod_flags_t mods = binding->param2;

    int ret = raise_mods(mods, false, event.timestamp);
    int ret_layer = zmk_keymap_layer_deactivate(layer);

    return ret < 0 ? ret : ret_layer;
}

static const struct behavior_driver_api behavior_layer_mod_driver_api = {
    .binding_pressed = on_layer_mod_pressed,
    .binding_released = on_layer_mod_released,
};

#define LM_INST(n)                                                                                 \
    BEHAVIOR_DT_INST_DEFINE(n, NULL, NULL, NULL, NULL, POST_KERNEL,                                \
                            CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &behavior_layer_mod_driver_api);

DT_INST_FOREACH_STATUS_OKAY(LM_INST)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
