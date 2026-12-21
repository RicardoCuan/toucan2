zephyr_library()
zephyr_library_include_directories(${APPLICATION_SOURCE_DIR}/include)
# The layer-mod behavior calls keymap/HID functions that ZMK only builds on the
# central (or non-split) side, so the peripheral half must not compile it.
if ((NOT CONFIG_ZMK_SPLIT) OR CONFIG_ZMK_SPLIT_ROLE_CENTRAL)
  zephyr_library_sources(src/behaviors/behavior_layer_mod.c)
endif()
