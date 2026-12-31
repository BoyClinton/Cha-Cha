# Hand-written game code replacing recompiled functions (config/overrides.txt lists them; CLAUDE.md conventions).
add_library(mh3u_game_src STATIC game/boot_prompts.cpp game/boot_prompts.h game/filters.cpp game/filters.h
  game/frame_limit.cpp game/frame_limit.h game/monster_hp.cpp game/monster_hp.h game/text_trace.cpp game/text_trace.h game/item_sets.cpp game/item_sets.h
  game/carving.cpp game/carving.h game/delivery.cpp game/delivery.h game/quest_markers.cpp game/quest_markers.h game/menu_mouse.cpp game/menu_mouse.h
  game/camera_speed.cpp game/camera_speed.h game/modern_camera.cpp game/modern_camera.h game/play_log.cpp game/play_log.h game/windpress.cpp game/windpress.h game/grab_escape.cpp game/grab_escape.h game/hammer_spin.cpp game/hammer_spin.h game/lance_charge.cpp game/lance_charge.h
  game/game_options.cpp game/game_options.h game/gui_util.cpp game/gui_util.h
  game/settings_page.cpp game/settings_page.h
  game/mods.cpp game/mods.h game/dlc_menu.cpp game/dlc_menu.h game/field_gfx.cpp game/field_gfx.h
  game/soft_keyboard.cpp game/soft_keyboard.h
  game/net_backend.cpp game/net_backend.h game/net_wire.h)
target_include_directories(mh3u_game_src PUBLIC game)
target_link_libraries(mh3u_game_src PUBLIC mh3u_recomp_game mh3u_core)
if(WIN32)
  target_link_libraries(mh3u_game_src PRIVATE ws2_32)  # net_backend.cpp
endif()

# what the network backend accepts from the network
add_executable(net_wire_test game/net_wire_test.cpp)
add_test(NAME game_net_wire COMMAND net_wire_test)
