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
#include <drivers/behavior.h>
#include <zephyr/logging/log.h>

#include <zmk/behavior.h>
#include <zmk/endpoints.h>
#include <zmk/hid.h>
#include <zmk/keymap.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

static int on_layer_mod_pressed(struct zmk_behavior_binding *binding,
                                struct zmk_behavior_binding_event event) {
    // TEMP DIAG: type "x" on press so we can see whether this behavior runs.
    zmk_hid_keyboard_press(0x1B);
    zmk_endpoints_send_report(HID_USAGE_KEY);
    const zmk_keymap_layer_id_t layer = binding->param1;
    const zmk_mod_flags_t mods = binding->param2;


    int ret = zmk_keymap_layer_activate(layer);
    if (ret < 0) {
        return ret;
    }

    // zmk_hid_register_mods() only updates the local modifier state. It does not
    // send a report, so push one here or the host never sees the modifier when
    // this key is tapped alone (e.g. Start menu on tap).
    ret = zmk_hid_register_mods(mods);
    if (ret < 0) {
        zmk_keymap_layer_deactivate(layer);
        return ret;
    }

    return zmk_endpoints_send_report(HID_USAGE_KEY);
}

static int on_layer_mod_released(struct zmk_behavior_binding *binding,
                                 struct zmk_behavior_binding_event event) {
    // TEMP DIAG: release the "x".
    zmk_hid_keyboard_release(0x1B);
    zmk_endpoints_send_report(HID_USAGE_KEY);
    const zmk_keymap_layer_id_t layer = binding->param1;
    const zmk_mod_flags_t mods = binding->param2;


    int ret = zmk_hid_unregister_mods(mods);
    int ret_layer = zmk_keymap_layer_deactivate(layer);

    // Send the release report, same reason as in the pressed handler.
    int ret_report = zmk_endpoints_send_report(HID_USAGE_KEY);

    if (ret < 0) {
        return ret;
    }
    return ret_layer < 0 ? ret_layer : ret_report;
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
