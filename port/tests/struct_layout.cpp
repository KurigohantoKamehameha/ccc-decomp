// Written by port/tools/struct_layout.py. The numbers are those of the original compiler for the PSP.
#include "game/action.h"
#include "game/action_funcs.h"
#include "game/actor.h"
#include "game/actor_actions.h"
#include "game/actor_ai_params.h"
#include "game/actor_callback.h"
#include "game/actor_callback_funcs.h"
#include "game/actor_contributions.h"
#include "game/actor_effects.h"
#include "game/actor_fade.h"
#include "game/actor_flag_groups.h"
#include "game/actor_flags.h"
#include "game/actor_funcs.h"
#include "game/actor_gauge.h"
#include "game/actor_globals.h"
#include "game/actor_kinds.h"
#include "game/actor_motion.h"
#include "game/actor_params.h"
#include "game/actor_ref_funcs.h"
#include "game/actor_rule.h"
#include "game/actor_textures_funcs.h"
#include "game/advice.h"
#include "game/advice_funcs.h"
#include "game/advice_global_funcs.h"
#include "game/advice_globals.h"
#include "game/advice_state_funcs.h"
#include "game/ai_conditions.h"
#include "game/ai_events.h"
#include "game/ai_script.h"
#include "game/angle.h"
#include "game/angle_funcs.h"
#include "game/angle_globals.h"
#include "game/anim_arc.h"
#include "game/anim_arc_entry_funcs.h"
#include "game/anim_arc_funcs.h"
#include "game/anim_arc_header_funcs.h"
#include "game/anim_timing.h"
#include "game/area_funcs.h"
#include "game/area_route.h"
#include "game/area_route_funcs.h"
#include "game/area_route_globals.h"
#include "game/area_shape.h"
#include "game/area_shape_funcs.h"
#include "game/area_shape_globals.h"
#include "game/area_title.h"
#include "game/area_title_funcs.h"
#include "game/area_title_globals.h"
#include "game/area_trigger_funcs.h"
#include "game/array_funcs.h"
#include "game/asset_buffer.h"
#include "game/asset_selection.h"
#include "game/asset_table_funcs.h"
#include "game/asset_table_globals.h"
#include "game/at3_funcs.h"
#include "game/at3_globals.h"
#include "game/atk_data_funcs.h"
#include "game/atk_data_globals.h"
#include "game/atrac.h"
#include "game/atrac_funcs.h"
#include "game/backlog.h"
#include "game/backlog_buffer.h"
#include "game/backlog_funcs.h"
#include "game/backlog_globals.h"
#include "game/battle.h"
#include "game/battle_action_funcs.h"
#include "game/battle_bgm.h"
#include "game/battle_bgm_funcs.h"
#include "game/battle_bgm_globals.h"
#include "game/battle_camera.h"
#include "game/battle_camera_funcs.h"
#include "game/battle_cmd_funcs.h"
#include "game/battle_digits.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_effect_globals.h"
#include "game/battle_effect_loader_funcs.h"
#include "game/battle_effect_loader_globals.h"
#include "game/battle_effect_path_funcs.h"
#include "game/battle_effect_paths.h"
#include "game/battle_effect_paths_funcs.h"
#include "game/battle_event_funcs.h"
#include "game/battle_fade.h"
#include "game/battle_fade_funcs.h"
#include "game/battle_fade_globals.h"
#include "game/battle_field_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_globals.h"
#include "game/battle_globals_funcs.h"
#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_hud_globals.h"
#include "game/battle_mem.h"
#include "game/battle_mem_funcs.h"
#include "game/battle_mem_globals.h"
#include "game/battle_menu_funcs.h"
#include "game/battle_motion_funcs.h"
#include "game/battle_movement.h"
#include "game/battle_param.h"
#include "game/battle_prop.h"
#include "game/battle_prop_funcs.h"
#include "game/battle_side_funcs.h"
#include "game/battle_skills.h"
#include "game/battle_start_funcs.h"
#include "game/battle_state_funcs.h"
#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/battle_unit_globals.h"
#include "game/bbc_funcs.h"
#include "game/beginning.h"
#include "game/beginning_funcs.h"
#include "game/beginning_globals.h"
#include "game/bg_anim_part_list_funcs.h"
#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/bg_field_globals.h"
#include "game/bg_field_model.h"
#include "game/bg_model_list_funcs.h"
#include "game/bg_part_list_funcs.h"
#include "game/bg_sound_bank_list_funcs.h"
#include "game/binder.h"
#include "game/binder_funcs.h"
#include "game/binder_globals.h"
#include "game/blink_funcs.h"
#include "game/block_cell.h"
#include "game/block_heap.h"
#include "game/block_heap_funcs.h"
#include "game/block_heap_globals.h"
#include "game/bone_funcs.h"
#include "game/bone_model.h"
#include "game/bone_ref_funcs.h"
#include "game/bool.h"
#include "game/box_funcs.h"
#include "game/bpt.h"
#include "game/bpt_funcs.h"
#include "game/bpt_globals.h"
#include "game/bust_tex.h"
#include "game/bust_tex_entry_funcs.h"
#include "game/bust_tex_funcs.h"
#include "game/bust_tex_globals.h"
#include "game/byte_flag.h"
#include "game/cam_anim_funcs.h"
#include "game/cam_bank.h"
#include "game/cam_bank_funcs.h"
#include "game/cam_track.h"
#include "game/camera.h"
#include "game/camera_funcs.h"
#include "game/camera_globals.h"
#include "game/camera_params.h"
#include "game/cha_data_funcs.h"
#include "game/cha_data_globals.h"
#include "game/char_table.h"
#include "game/char_table_funcs.h"
#include "game/char_table_globals.h"
#include "game/chara_anim_paks.h"
#include "game/chara_anim_paks_funcs.h"
#include "game/chara_anim_paks_globals.h"
#include "game/chara_assets_funcs.h"
#include "game/chara_assets_globals.h"
#include "game/chara_data_flags.h"
#include "game/chara_data_funcs.h"
#include "game/chara_data_globals.h"
#include "game/chara_flag.h"
#include "game/chara_flag_funcs.h"
#include "game/chara_flag_globals.h"
#include "game/chara_funcs.h"
#include "game/chara_globals.h"
#include "game/chara_id_funcs.h"
#include "game/chara_ids.h"
#include "game/chara_model_pak_funcs.h"
#include "game/chara_model_pak_globals.h"
#include "game/chara_pack_entry.h"
#include "game/chara_pack_entry_funcs.h"
#include "game/chara_pack_entry_globals.h"
#include "game/chara_pack_funcs.h"
#include "game/chara_param_funcs.h"
#include "game/chara_res_funcs.h"
#include "game/chara_rotation_list.h"
#include "game/chara_rotation_list_funcs.h"
#include "game/chara_rotation_list_globals.h"
#include "game/chara_sound_funcs.h"
#include "game/chara_table_funcs.h"
#include "game/chara_viewer.h"
#include "game/chara_viewer_funcs.h"
#include "game/chara_viewer_globals.h"
#include "game/character_assets.h"
#include "game/character_data.h"
#include "game/checkpoint_funcs.h"
#include "game/checkpoint_globals.h"
#include "game/choice.h"
#include "game/choice_funcs.h"
#include "game/choice_globals.h"
#include "game/chunk_funcs.h"
#include "game/collision.h"
#include "game/collision_data_funcs.h"
#include "game/collision_data_globals.h"
#include "game/collision_funcs.h"
#include "game/collision_group.h"
#include "game/collision_group_funcs.h"
#include "game/collision_list_funcs.h"
#include "game/collision_list_globals.h"
#include "game/color.h"
#include "game/color4444_funcs.h"
#include "game/color5551_funcs.h"
#include "game/color565_funcs.h"
#include "game/color8888_funcs.h"
#include "game/color_anim.h"
#include "game/color_anim_funcs.h"
#include "game/color_keys_funcs.h"
#include "game/command_funcs.h"
#include "game/common_ui_funcs.h"
#include "game/common_ui_globals.h"
#include "game/config_funcs.h"
#include "game/costume.h"
#include "game/costume_color_funcs.h"
#include "game/costume_palettes.h"
#include "game/costume_palettes_funcs.h"
#include "game/crt_funcs.h"
#include "game/crt_globals.h"
#include "game/d_list_funcs.h"
#include "game/damage_funcs.h"
#include "game/day_end.h"
#include "game/day_end_funcs.h"
#include "game/day_end_global_funcs.h"
#include "game/day_end_globals.h"
#include "game/day_end_state_funcs.h"
#include "game/day_funcs.h"
#include "game/day_result.h"
#include "game/day_result_funcs.h"
#include "game/day_result_globals.h"
#include "game/dead_end.h"
#include "game/dead_end_funcs.h"
#include "game/dead_end_global_funcs.h"
#include "game/dead_end_globals.h"
#include "game/dead_end_state_funcs.h"
#include "game/debug_funcs.h"
#include "game/debug_globals.h"
#include "game/demo_scene_funcs.h"
#include "game/demo_scene_globals.h"
#include "game/demo_state_funcs.h"
#include "game/design_data.h"
#include "game/design_data_funcs.h"
#include "game/design_parts.h"
#include "game/dialog_box_funcs.h"
#include "game/dialog_funcs.h"
#include "game/dialog_globals.h"
#include "game/digits_funcs.h"
#include "game/direction_keys_funcs.h"
#include "game/dispatch.h"
#include "game/dlist.h"
#include "game/dns_funcs.h"
#include "game/dungeon_damage.h"
#include "game/dungeon_damage_funcs.h"
#include "game/dungeon_damage_globals.h"
#include "game/dungeon_hud.h"
#include "game/dungeon_hud_funcs.h"
#include "game/dungeon_hud_globals.h"
#include "game/dungeon_icon.h"
#include "game/dungeon_icon_entry_funcs.h"
#include "game/dungeon_icon_funcs.h"
#include "game/dungeon_icon_globals.h"
#include "game/dungeon_log_funcs.h"
#include "game/dungeon_map.h"
#include "game/dungeon_map_funcs.h"
#include "game/dungeon_menu.h"
#include "game/dungeon_menu_funcs.h"
#include "game/dungeon_menu_globals.h"
#include "game/dungeon_next.h"
#include "game/dungeon_next_funcs.h"
#include "game/dungeon_next_globals.h"
#include "game/dungeon_select.h"
#include "game/dungeon_select_funcs.h"
#include "game/dungeon_select_globals.h"
#include "game/dungeon_select_state_funcs.h"
#include "game/edram_funcs.h"
#include "game/edram_globals.h"
#include "game/effect.h"
#include "game/effect_bone_funcs.h"
#include "game/effect_camera_funcs.h"
#include "game/effect_context_funcs.h"
#include "game/effect_context_globals.h"
#include "game/effect_follow_funcs.h"
#include "game/effect_follow_globals.h"
#include "game/effect_funcs.h"
#include "game/effect_globals.h"
#include "game/effect_handle_funcs.h"
#include "game/effect_heap.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_heap_globals.h"
#include "game/effect_list.h"
#include "game/effect_list_funcs.h"
#include "game/effect_lists_funcs.h"
#include "game/effect_model.h"
#include "game/effect_model_funcs.h"
#include "game/effect_model_globals.h"
#include "game/effect_name_funcs.h"
#include "game/effect_pack.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_pack_globals.h"
#include "game/effect_pack_pool_funcs.h"
#include "game/effect_pack_pool_globals.h"
#include "game/effect_ref_funcs.h"
#include "game/effect_render.h"
#include "game/effect_render_funcs.h"
#include "game/effect_render_globals.h"
#include "game/effect_screen_funcs.h"
#include "game/effect_slot.h"
#include "game/effect_slot_funcs.h"
#include "game/effect_slots_funcs.h"
#include "game/effect_slots_globals.h"
#include "game/effect_system_funcs.h"
#include "game/effect_system_globals.h"
#include "game/effect_texture.h"
#include "game/effect_texture_funcs.h"
#include "game/effect_time_funcs.h"
#include "game/effect_track.h"
#include "game/effect_track_funcs.h"
#include "game/effect_track_pool_funcs.h"
#include "game/effect_track_pool_globals.h"
#include "game/effect_type_funcs.h"
#include "game/effect_view.h"
#include "game/effect_work.h"
#include "game/elem_funcs.h"
#include "game/emitter.h"
#include "game/emitter_dir_anim_funcs.h"
#include "game/emitter_entry.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/emitter_pool_globals.h"
#include "game/emitter_pos_anim_funcs.h"
#include "game/emitter_rate_anim_funcs.h"
#include "game/emitter_shape_anim_funcs.h"
#include "game/enemy_atk_funcs.h"
#include "game/enemy_atk_globals.h"
#include "game/enemy_flag.h"
#include "game/enemy_id_funcs.h"
#include "game/enemy_param_funcs.h"
#include "game/enemy_param_globals.h"
#include "game/equip_funcs.h"
#include "game/equip_global_funcs.h"
#include "game/equip_globals.h"
#include "game/equip_menu.h"
#include "game/equip_menu_funcs.h"
#include "game/equip_menu_globals.h"
#include "game/equip_menu_state_funcs.h"
#include "game/event.h"
#include "game/event_actor_funcs.h"
#include "game/event_actor_restore_funcs.h"
#include "game/event_cam_bank_funcs.h"
#include "game/event_effect_file_funcs.h"
#include "game/event_file.h"
#include "game/event_funcs.h"
#include "game/event_globals.h"
#include "game/event_hidden_actor_funcs.h"
#include "game/event_model.h"
#include "game/event_model_funcs.h"
#include "game/event_model_globals.h"
#include "game/event_model_slot_funcs.h"
#include "game/event_motion_funcs.h"
#include "game/event_motion_start_funcs.h"
#include "game/event_pak_funcs.h"
#include "game/event_pak_name_funcs.h"
#include "game/event_pak_request_funcs.h"
#include "game/event_picture_funcs.h"
#include "game/event_res.h"
#include "game/event_res_funcs.h"
#include "game/event_res_globals.h"
#include "game/event_sound_bank_funcs.h"
#include "game/event_texture_funcs.h"
#include "game/event_ui.h"
#include "game/event_ui_funcs.h"
#include "game/event_ui_globals.h"
#include "game/event_ui_state_funcs.h"
#include "game/fade_rect.h"
#include "game/fade_rect_funcs.h"
#include "game/field_asset_funcs.h"
#include "game/field_dialog.h"
#include "game/field_dialog_funcs.h"
#include "game/field_dialog_globals.h"
#include "game/field_directory.h"
#include "game/field_directory_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/field_effect_globals.h"
#include "game/field_file.h"
#include "game/field_funcs.h"
#include "game/field_globals.h"
#include "game/field_map.h"
#include "game/field_map_funcs.h"
#include "game/field_map_globals.h"
#include "game/field_model.h"
#include "game/field_model_funcs.h"
#include "game/field_model_globals.h"
#include "game/field_model_instance_funcs.h"
#include "game/field_model_slot_funcs.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/field_obj_globals.h"
#include "game/field_obj_list.h"
#include "game/field_scene.h"
#include "game/field_scene_funcs.h"
#include "game/field_scene_globals.h"
#include "game/field_screen_funcs.h"
#include "game/field_screen_globals.h"
#include "game/field_settings_funcs.h"
#include "game/field_state_funcs.h"
#include "game/field_status.h"
#include "game/field_status_funcs.h"
#include "game/field_trap_funcs.h"
#include "game/field_trigger_funcs.h"
#include "game/field_trigger_globals.h"
#include "game/field_ui_funcs.h"
#include "game/field_wave.h"
#include "game/file_buf_funcs.h"
#include "game/file_buffer.h"
#include "game/file_buffer_funcs.h"
#include "game/file_buffer_globals.h"
#include "game/file_funcs.h"
#include "game/file_globals.h"
#include "game/file_ref.h"
#include "game/file_ref_funcs.h"
#include "game/file_sys_funcs.h"
#include "game/file_task.h"
#include "game/file_task_funcs.h"
#include "game/file_task_globals.h"
#include "game/fixed_pool_funcs.h"
#include "game/flag_funcs.h"
#include "game/flag_ranges.h"
#include "game/flow_state_funcs.h"
#include "game/flow_state_globals.h"
#include "game/font_funcs.h"
#include "game/font_globals.h"
#include "game/footstep_funcs.h"
#include "game/force_anim_funcs.h"
#include "game/force_anim_globals.h"
#include "game/force_inline.h"
#include "game/force_keys_funcs.h"
#include "game/frame_funcs.h"
#include "game/frame_globals.h"
#include "game/frustum_funcs.h"
#include "game/gallery.h"
#include "game/gallery_funcs.h"
#include "game/gallery_globals.h"
#include "game/gallery_screen.h"
#include "game/gallery_state_funcs.h"
#include "game/gallery_tex_list.h"
#include "game/gallery_tex_list_funcs.h"
#include "game/game_camera.h"
#include "game/game_camera_funcs.h"
#include "game/game_camera_globals.h"
#include "game/game_flag_guard.h"
#include "game/game_flag_guard_funcs.h"
#include "game/game_flags.h"
#include "game/game_flow.h"
#include "game/game_flow_funcs.h"
#include "game/game_flow_globals.h"
#include "game/game_funcs.h"
#include "game/game_globals.h"
#include "game/game_over.h"
#include "game/game_over_funcs.h"
#include "game/game_over_globals.h"
#include "game/game_over_menu_funcs.h"
#include "game/game_over_scene_funcs.h"
#include "game/game_over_scene_globals.h"
#include "game/game_over_state_funcs.h"
#include "game/game_state_funcs.h"
#include "game/game_ui_funcs.h"
#include "game/gauge.h"
#include "game/gauge_funcs.h"
#include "game/geom_funcs.h"
#include "game/gfx_cmd.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_cmd_globals.h"
#include "game/gfx_cmds.h"
#include "game/gfx_funcs.h"
#include "game/gfx_globals.h"
#include "game/gfx_light.h"
#include "game/gfx_vertex.h"
#include "game/glyph_map.h"
#include "game/glyph_map_funcs.h"
#include "game/gu.h"
#include "game/heap3_funcs.h"
#include "game/heap3_globals.h"
#include "game/heap_funcs.h"
#include "game/heap_globals.h"
#include "game/hidden_request.h"
#include "game/hit_effect_params.h"
#include "game/hit_effects_funcs.h"
#include "game/hougu_field_funcs.h"
#include "game/hud_funcs.h"
#include "game/hud_globals.h"
#include "game/hud_help.h"
#include "game/hud_help_funcs.h"
#include "game/hud_text_funcs.h"
#include "game/hunting_funcs.h"
#include "game/hunting_get.h"
#include "game/hunting_get_funcs.h"
#include "game/hunting_get_globals.h"
#include "game/hunting_hud.h"
#include "game/hunting_hud_funcs.h"
#include "game/hunting_hud_globals.h"
#include "game/if_model.h"
#include "game/if_model_funcs.h"
#include "game/if_model_globals.h"
#include "game/info_mat_pop.h"
#include "game/info_mat_pop_funcs.h"
#include "game/info_mat_pop_global_funcs.h"
#include "game/info_mat_pop_globals.h"
#include "game/info_mat_pop_state_funcs.h"
#include "game/info_matrix.h"
#include "game/info_matrix_ex_funcs.h"
#include "game/info_matrix_files.h"
#include "game/info_matrix_funcs.h"
#include "game/info_matrix_globals.h"
#include "game/info_matrix_groups_funcs.h"
#include "game/info_matrix_rules_funcs.h"
#include "game/info_matrix_state_funcs.h"
#include "game/info_rank_funcs.h"
#include "game/install.h"
#include "game/install_entry_funcs.h"
#include "game/install_funcs.h"
#include "game/install_globals.h"
#include "game/install_notice.h"
#include "game/install_notice_funcs.h"
#include "game/install_notice_globals.h"
#include "game/install_task.h"
#include "game/install_task_funcs.h"
#include "game/install_task_globals.h"
#include "game/int_ring.h"
#include "game/int_ring_funcs.h"
#include "game/int_ring_globals.h"
#include "game/inventory_funcs.h"
#include "game/item_funcs.h"
#include "game/item_globals.h"
#include "game/item_menu.h"
#include "game/item_menu_funcs.h"
#include "game/item_menu_globals.h"
#include "game/item_menu_icon_funcs.h"
#include "game/item_menu_row_funcs.h"
#include "game/item_menu_state_funcs.h"
#include "game/item_param.h"
#include "game/item_param_funcs.h"
#include "game/key_anim.h"
#include "game/key_anim_funcs.h"
#include "game/layout.h"
#include "game/layout_bind_funcs.h"
#include "game/layout_camera.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_mob_funcs.h"
#include "game/layout_part_funcs.h"
#include "game/layout_part_pos.h"
#include "game/layout_parts.h"
#include "game/layout_res.h"
#include "game/layout_res_funcs.h"
#include "game/layout_res_globals.h"
#include "game/layout_script_funcs.h"
#include "game/layout_set_funcs.h"
#include "game/lens_flare_funcs.h"
#include "game/level_data_funcs.h"
#include "game/level_funcs.h"
#include "game/level_globals.h"
#include "game/libc_funcs.h"
#include "game/light_box.h"
#include "game/list_cursor.h"
#include "game/list_cursor_funcs.h"
#include "game/list_funcs.h"
#include "game/list_link_funcs.h"
#include "game/list_node.h"
#include "game/load_screen.h"
#include "game/load_screen_funcs.h"
#include "game/load_screen_globals.h"
#include "game/load_wait_funcs.h"
#include "game/load_wait_globals.h"
#include "game/load_wait_state_funcs.h"
#include "game/load_wait_state_globals.h"
#include "game/logo.h"
#include "game/logo_funcs.h"
#include "game/logo_globals.h"
#include "game/look_at_funcs.h"
#include "game/look_at_globals.h"
#include "game/look_at_npc_funcs.h"
#include "game/look_pose.h"
#include "game/look_pose_funcs.h"
#include "game/look_turn_funcs.h"
#include "game/lz_funcs.h"
#include "game/main_menu.h"
#include "game/main_menu_equip_page_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/main_menu_globals.h"
#include "game/main_menu_item_page_funcs.h"
#include "game/main_menu_packs_funcs.h"
#include "game/main_menu_packs_globals.h"
#include "game/main_menu_save_page_funcs.h"
#include "game/main_menu_sg_page_funcs.h"
#include "game/main_menu_state_funcs.h"
#include "game/main_menu_status_page_funcs.h"
#include "game/master_funcs.h"
#include "game/master_param_funcs.h"
#include "game/master_param_globals.h"
#include "game/mat4_axes.h"
#include "game/mat4_funcs.h"
#include "game/mat4_globals.h"
#include "game/material_anim.h"
#include "game/material_anim_funcs.h"
#include "game/material_key.h"
#include "game/math_funcs.h"
#include "game/mem_file_funcs.h"
#include "game/mem_funcs.h"
#include "game/mem_globals.h"
#include "game/menu_funcs.h"
#include "game/menu_globals.h"
#include "game/menu_groups.h"
#include "game/menu_icons.h"
#include "game/menu_indicator_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/message_speed_funcs.h"
#include "game/minimap.h"
#include "game/minimap_flags_funcs.h"
#include "game/minimap_funcs.h"
#include "game/minimap_globals.h"
#include "game/mission.h"
#include "game/mission_funcs.h"
#include "game/mission_global_funcs.h"
#include "game/mission_globals.h"
#include "game/mission_state_funcs.h"
#include "game/mob.h"
#include "game/mob_anim.h"
#include "game/mob_anim_funcs.h"
#include "game/mob_funcs.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/mob_task_funcs.h"
#include "game/mode_select.h"
#include "game/mode_select_funcs.h"
#include "game/mode_select_globals.h"
#include "game/model.h"
#include "game/model_clip_funcs.h"
#include "game/model_data.h"
#include "game/model_funcs.h"
#include "game/model_globals.h"
#include "game/model_ops.h"
#include "game/model_parts.h"
#include "game/money_funcs.h"
#include "game/motion.h"
#include "game/motion_data.h"
#include "game/motion_funcs.h"
#include "game/motion_keys_funcs.h"
#include "game/motion_pak.h"
#include "game/motion_pak_funcs.h"
#include "game/motion_set.h"
#include "game/motion_set_funcs.h"
#include "game/move_select_funcs.h"
#include "game/movie_audio.h"
#include "game/movie_audio_funcs.h"
#include "game/movie_audio_globals.h"
#include "game/movie_flags.h"
#include "game/movie_flags_funcs.h"
#include "game/movie_funcs.h"
#include "game/movie_globals.h"
#include "game/movie_playback.h"
#include "game/movie_ring.h"
#include "game/movie_ring_funcs.h"
#include "game/movie_ring_globals.h"
#include "game/movie_stream_pair.h"
#include "game/movie_sync.h"
#include "game/movie_sync_funcs.h"
#include "game/movie_sync_globals.h"
#include "game/movie_time.h"
#include "game/movie_time_funcs.h"
#include "game/movie_time_globals.h"
#include "game/movie_video.h"
#include "game/movie_video_funcs.h"
#include "game/movie_video_globals.h"
#include "game/msg_dialog.h"
#include "game/msg_dialog_funcs.h"
#include "game/msg_dialog_globals.h"
#include "game/msg_dialog_task.h"
#include "game/msg_dialog_task_funcs.h"
#include "game/msg_dialog_task_globals.h"
#include "game/mutex_funcs.h"
#include "game/my_room.h"
#include "game/my_room_funcs.h"
#include "game/my_room_globals.h"
#include "game/my_room_item_funcs.h"
#include "game/my_room_param.h"
#include "game/my_room_state_funcs.h"
#include "game/my_room_task_funcs.h"
#include "game/my_room_task_globals.h"
#include "game/name_entry.h"
#include "game/name_entry_funcs.h"
#include "game/name_entry_globals.h"
#include "game/name_entry_res_funcs.h"
#include "game/name_entry_state_funcs.h"
#include "game/name_plate_funcs.h"
#include "game/name_plate_globals.h"
#include "game/name_request.h"
#include "game/named_id.h"
#include "game/nav_grid.h"
#include "game/nav_grid_funcs.h"
#include "game/new_skill_params.h"
#include "game/next_objective_funcs.h"
#include "game/npc_pack_funcs.h"
#include "game/number_funcs.h"
#include "game/number_globals.h"
#include "game/obj_file.h"
#include "game/obj_file_entry_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/obj_file_globals.h"
#include "game/objective_timer_funcs.h"
#include "game/objective_timer_globals.h"
#include "game/offset_anim_funcs.h"
#include "game/offset_keys_funcs.h"
#include "game/option_config.h"
#include "game/option_config_funcs.h"
#include "game/option_menu.h"
#include "game/option_menu_funcs.h"
#include "game/option_menu_global_funcs.h"
#include "game/option_menu_globals.h"
#include "game/option_menu_state_funcs.h"
#include "game/osioki.h"
#include "game/osioki_funcs.h"
#include "game/osioki_globals.h"
#include "game/osioki_paths_funcs.h"
#include "game/osioki_state_funcs.h"
#include "game/pack_file.h"
#include "game/pack_file_funcs.h"
#include "game/pad.h"
#include "game/pad_buttons.h"
#include "game/pad_funcs.h"
#include "game/pad_repeat.h"
#include "game/pak_funcs.h"
#include "game/pak_globals.h"
#include "game/pak_list_global_funcs.h"
#include "game/palette.h"
#include "game/palette16x16_funcs.h"
#include "game/palette16x32_funcs.h"
#include "game/palette256x16_funcs.h"
#include "game/palette256x32_funcs.h"
#include "game/palette_anim.h"
#include "game/palette_anim_funcs.h"
#include "game/palette_funcs.h"
#include "game/palette_list.h"
#include "game/palette_list_funcs.h"
#include "game/palette_slot_funcs.h"
#include "game/panel_surface.h"
#include "game/param_funcs.h"
#include "game/param_tables_funcs.h"
#include "game/param_tables_globals.h"
#include "game/part_collision.h"
#include "game/part_collision_funcs.h"
#include "game/part_id.h"
#include "game/particle.h"
#include "game/particle_funcs.h"
#include "game/particle_globals.h"
#include "game/particle_list.h"
#include "game/particle_list_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/particle_pool_globals.h"
#include "game/particle_spawn.h"
#include "game/party_funcs.h"
#include "game/path_funcs.h"
#include "game/plane_funcs.h"
#include "game/play_time_funcs.h"
#include "game/player_funcs.h"
#include "game/player_globals.h"
#include "game/poem.h"
#include "game/poem_base_funcs.h"
#include "game/poem_base_globals.h"
#include "game/poem_funcs.h"
#include "game/poem_global_funcs.h"
#include "game/poem_globals.h"
#include "game/poem_light_source.h"
#include "game/poem_task.h"
#include "game/poem_task_funcs.h"
#include "game/poem_task_globals.h"
#include "game/poem_task_state_funcs.h"
#include "game/popup_dialog.h"
#include "game/popup_dialog_funcs.h"
#include "game/popup_dialog_globals.h"
#include "game/portrait_funcs.h"
#include "game/position_keys_funcs.h"
#include "game/power_funcs.h"
#include "game/prim_filter.h"
#include "game/prim_filter_funcs.h"
#include "game/prim_filter_globals.h"
#include "game/prim_task_funcs.h"
#include "game/prim_task_globals.h"
#include "game/proc_funcs.h"
#include "game/progress.h"
#include "game/progress_funcs.h"
#include "game/progress_globals.h"
#include "game/progress_state_funcs.h"
#include "game/prop_table_funcs.h"
#include "game/prop_table_globals.h"
#include "game/psp_funcs.h"
#include "game/ptr_ref.h"
#include "game/random_funcs.h"
#include "game/random_globals.h"
#include "game/recovery.h"
#include "game/recovery_funcs.h"
#include "game/rect.h"
#include "game/reizyu.h"
#include "game/reizyu_funcs.h"
#include "game/reizyu_globals.h"
#include "game/reizyu_leo_funcs.h"
#include "game/reizyu_leo_globals.h"
#include "game/render_queue.h"
#include "game/render_queue_funcs.h"
#include "game/render_queue_globals.h"
#include "game/render_task.h"
#include "game/render_task_funcs.h"
#include "game/res_table.h"
#include "game/res_table_funcs.h"
#include "game/res_table_globals.h"
#include "game/resident_data_funcs.h"
#include "game/rng.h"
#include "game/rot_anim_funcs.h"
#include "game/rotation_keys_funcs.h"
#include "game/save.h"
#include "game/save_bit_funcs.h"
#include "game/save_config_funcs.h"
#include "game/save_data_funcs.h"
#include "game/save_data_globals.h"
#include "game/save_data_params.h"
#include "game/save_dialog.h"
#include "game/save_dialog_funcs.h"
#include "game/save_dialog_task.h"
#include "game/save_dialog_task_funcs.h"
#include "game/save_dialog_task_globals.h"
#include "game/save_funcs.h"
#include "game/save_globals.h"
#include "game/save_menu.h"
#include "game/save_menu_funcs.h"
#include "game/save_menu_globals.h"
#include "game/save_menu_state_funcs.h"
#include "game/scale_anim_funcs.h"
#include "game/scale_keys_funcs.h"
#include "game/scenes.h"
#include "game/screen_break.h"
#include "game/screen_break_funcs.h"
#include "game/screen_break_globals.h"
#include "game/screen_buffers.h"
#include "game/screen_filter.h"
#include "game/screen_filter_funcs.h"
#include "game/screen_filter_globals.h"
#include "game/screen_fx_funcs.h"
#include "game/screen_fx_globals.h"
#include "game/screen_state.h"
#include "game/script.h"
#include "game/script_context.h"
#include "game/script_context_funcs.h"
#include "game/script_context_globals.h"
#include "game/script_funcs.h"
#include "game/script_globals.h"
#include "game/script_op_funcs.h"
#include "game/script_state.h"
#include "game/script_strings.h"
#include "game/script_task.h"
#include "game/script_task_funcs.h"
#include "game/script_task_globals.h"
#include "game/script_task_list_funcs.h"
#include "game/script_task_list_globals.h"
#include "game/scroll_bar.h"
#include "game/scroll_bar_funcs.h"
#include "game/scroll_bar_state_funcs.h"
#include "game/se_funcs.h"
#include "game/se_globals.h"
#include "game/se_ids.h"
#include "game/se_voice_funcs.h"
#include "game/se_voice_globals.h"
#include "game/segment_funcs.h"
#include "game/select.h"
#include "game/select_funcs.h"
#include "game/select_globals.h"
#include "game/selection_parts.h"
#include "game/servant_atk_funcs.h"
#include "game/servant_atk_globals.h"
#include "game/servant_param_funcs.h"
#include "game/servant_param_globals.h"
#include "game/servant_skill.h"
#include "game/servant_skill_funcs.h"
#include "game/servant_skill_globals.h"
#include "game/sg.h"
#include "game/sg_asset_funcs.h"
#include "game/sg_asset_globals.h"
#include "game/sg_chara_funcs.h"
#include "game/sg_dir.h"
#include "game/sg_dir_funcs.h"
#include "game/sg_dir_global_funcs.h"
#include "game/sg_dir_globals.h"
#include "game/sg_dir_state_funcs.h"
#include "game/sg_entry_funcs.h"
#include "game/sg_files.h"
#include "game/sg_funcs.h"
#include "game/sg_globals.h"
#include "game/sg_item_funcs.h"
#include "game/sg_line_funcs.h"
#include "game/sg_lines_funcs.h"
#include "game/sg_list.h"
#include "game/sg_list_funcs.h"
#include "game/sg_pack.h"
#include "game/sg_pack_funcs.h"
#include "game/sg_pack_globals.h"
#include "game/sg_screen_funcs.h"
#include "game/sg_state_funcs.h"
#include "game/sg_text_funcs.h"
#include "game/shadow.h"
#include "game/shadow_funcs.h"
#include "game/shadow_globals.h"
#include "game/shape_funcs.h"
#include "game/shape_keys_funcs.h"
#include "game/shop.h"
#include "game/shop_files.h"
#include "game/shop_funcs.h"
#include "game/shop_global_funcs.h"
#include "game/shop_globals.h"
#include "game/shop_panel_funcs.h"
#include "game/shop_panel_globals.h"
#include "game/shop_screen_funcs.h"
#include "game/shop_slot.h"
#include "game/shop_slot_funcs.h"
#include "game/shop_state_funcs.h"
#include "game/size_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/skill_data_globals.h"
#include "game/skill_entry_funcs.h"
#include "game/skill_funcs.h"
#include "game/skill_icon.h"
#include "game/skill_icon_funcs.h"
#include "game/skill_icon_globals.h"
#include "game/skill_icon_state_funcs.h"
#include "game/skill_motion_funcs.h"
#include "game/skill_set.h"
#include "game/slot_funcs.h"
#include "game/sound.h"
#include "game/sound_bank_funcs.h"
#include "game/sound_bank_globals.h"
#include "game/sound_bank_list.h"
#include "game/sound_effect.h"
#include "game/sound_funcs.h"
#include "game/sound_global_funcs.h"
#include "game/sound_globals.h"
#include "game/sound_system_funcs.h"
#include "game/speed_anim_funcs.h"
#include "game/speed_keys_funcs.h"
#include "game/sphere_funcs.h"
#include "game/staff_roll.h"
#include "game/staff_roll_funcs.h"
#include "game/staff_roll_global_funcs.h"
#include "game/staff_roll_globals.h"
#include "game/staff_roll_state_funcs.h"
#include "game/state_of.h"
#include "game/state_prop.h"
#include "game/status_list.h"
#include "game/status_list_funcs.h"
#include "game/status_list_globals.h"
#include "game/status_menu.h"
#include "game/status_menu_funcs.h"
#include "game/status_menu_globals.h"
#include "game/status_menu_state_funcs.h"
#include "game/stl.h"
#include "game/story_flags.h"
#include "game/story_funcs.h"
#include "game/story_vars.h"
#include "game/str_funcs.h"
#include "game/string_list.h"
#include "game/string_list_funcs.h"
#include "game/surface_funcs.h"
#include "game/surface_globals.h"
#include "game/surface_setup.h"
#include "game/svt_select.h"
#include "game/svt_select_funcs.h"
#include "game/svt_select_globals.h"
#include "game/svt_select_state_funcs.h"
#include "game/system_dialog.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"
#include "game/table_funcs.h"
#include "game/task.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/task_list_funcs.h"
#include "game/tex_bank.h"
#include "game/tex_bank_entry_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_bank_globals.h"
#include "game/tex_data_funcs.h"
#include "game/tex_pack_funcs.h"
#include "game/tex_ref.h"
#include "game/tex_ref_funcs.h"
#include "game/text_buf_funcs.h"
#include "game/text_field_funcs.h"
#include "game/text_funcs.h"
#include "game/text_globals.h"
#include "game/text_scroll.h"
#include "game/text_task_funcs.h"
#include "game/texture.h"
#include "game/texture_anim_funcs.h"
#include "game/texture_keys_funcs.h"
#include "game/time_icon.h"
#include "game/time_icon_funcs.h"
#include "game/time_icon_globals.h"
#include "game/title_advice.h"
#include "game/title_advice_funcs.h"
#include "game/title_advice_globals.h"
#include "game/title_funcs.h"
#include "game/title_globals.h"
#include "game/title_scene_funcs.h"
#include "game/title_scene_globals.h"
#include "game/title_screen.h"
#include "game/title_state_funcs.h"
#include "game/trail.h"
#include "game/trail_funcs.h"
#include "game/trail_strip.h"
#include "game/trail_strip_funcs.h"
#include "game/trail_task_funcs.h"
#include "game/trail_task_globals.h"
#include "game/treasure.h"
#include "game/treasure_funcs.h"
#include "game/treasure_globals.h"
#include "game/trigger_get.h"
#include "game/trigger_get_funcs.h"
#include "game/trigger_get_globals.h"
#include "game/trigger_use.h"
#include "game/trigger_use_funcs.h"
#include "game/trigger_use_globals.h"
#include "game/tutorial.h"
#include "game/tutorial_funcs.h"
#include "game/tutorial_globals.h"
#include "game/types.h"
#include "game/ui_funcs.h"
#include "game/unit_events.h"
#include "game/unit_pattern_funcs.h"
#include "game/unsized.h"
#include "game/use_scope_funcs.h"
#include "game/utility_status.h"
#include "game/uv_anim_data.h"
#include "game/uv_anim_data_funcs.h"
#include "game/uv_anim_funcs.h"
#include "game/uv_anim_pak.h"
#include "game/uv_anim_pak_funcs.h"
#include "game/uv_keys_funcs.h"
#include "game/value_anims.h"
#include "game/var_funcs.h"
#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"
#include "game/volatile_mem_funcs.h"
#include "game/volatile_mem_globals.h"
#include "game/vram.h"
#include "game/zoom_blur.h"

#include <stddef.h>

#define SIZE(type, size) static_assert(sizeof(type) == size, "size of " #type)
#define PLACE(type, member, place) static_assert(offsetof(type, member) == place, "place of " #type "::" #member)

SIZE(Action, 0x44);
PLACE(Action, preview, 0x0);
PLACE(Action, source, 0x4);
PLACE(Action, hp, 0x14);
PLACE(Action, mp, 0x18);
PLACE(Action, reduction, 0x1C);
PLACE(Action, recovery, 0x20);
PLACE(Action, effects, 0x24);
PLACE(Action, resistance, 0x3C);
PLACE(Action, defense, 0x40);
SIZE(ActionSource, 0x10);
PLACE(ActionSource, kind, 0x0);
PLACE(ActionSource, category, 0x4);
PLACE(ActionSource, item, 0x8);
PLACE(ActionSource, skill, 0xC);
SIZE(Actor, 0x1C10);
PLACE(Actor, f0, 0x0);
PLACE(Actor, f4, 0x4);
PLACE(Actor, f8, 0x8);
PLACE(Actor, kind, 0xC);
PLACE(Actor, scriptSlot, 0x10);
PLACE(Actor, id, 0x14);
PLACE(Actor, group, 0x18);
PLACE(Actor, flags, 0x1C);
PLACE(Actor, assetFlags, 0x20);
PLACE(Actor, linkId, 0x24);
PLACE(Actor, motionMode, 0x28);
PLACE(Actor, action, 0x2C);
PLACE(Actor, currentAction, 0x30);
PLACE(Actor, primaryAction, 0x34);
PLACE(Actor, secondaryAction, 0x38);
PLACE(Actor, options, 0x3C);
PLACE(Actor, stateFlags, 0x40);
PLACE(Actor, reactions, 0x44);
PLACE(Actor, actionFlags, 0x48);
PLACE(Actor, aiEvents, 0x4C);
PLACE(Actor, speed, 0x50);
PLACE(Actor, f54, 0x54);
PLACE(Actor, acceleration, 0x58);
PLACE(Actor, f5C, 0x5C);
PLACE(Actor, maxTurn, 0x60);
PLACE(Actor, hidden, 0x64);
PLACE(Actor, nextHidden, 0x68);
PLACE(Actor, f6C, 0x6C);
PLACE(Actor, fadeStep, 0x70);
PLACE(Actor, respawnTime, 0x74);
PLACE(Actor, respawnEvent, 0x78);
PLACE(Actor, frameCounter, 0x7C);
PLACE(Actor, f80, 0x80);
PLACE(Actor, serial, 0x84);
PLACE(Actor, hitIds, 0x88);
PLACE(Actor, hitIdCount, 0xC8);
PLACE(Actor, fCC, 0xCC);
PLACE(Actor, fD0, 0xD0);
PLACE(Actor, blinkTime, 0xD4);
PLACE(Actor, firstLock, 0xD8);
PLACE(Actor, secondLock, 0xDC);
PLACE(Actor, reappearDelay, 0xE0);
PLACE(Actor, safeTime, 0xE4);
PLACE(Actor, fade, 0xE8);
PLACE(Actor, script, 0x100);
PLACE(Actor, right, 0x1E0);
PLACE(Actor, up, 0x1F0);
PLACE(Actor, forward, 0x200);
PLACE(Actor, pos, 0x210);
PLACE(Actor, pad21C, 0x21C);
PLACE(Actor, returnPos, 0x220);
PLACE(Actor, returnPitch, 0x230);
PLACE(Actor, returnYaw, 0x234);
PLACE(Actor, returnRoll, 0x238);
PLACE(Actor, pad23C, 0x23C);
PLACE(Actor, buttons, 0x240);
PLACE(Actor, stickX, 0x254);
PLACE(Actor, stickY, 0x258);
PLACE(Actor, pad25C, 0x25C);
PLACE(Actor, script2, 0x260);
PLACE(Actor, aiGoal, 0x340);
PLACE(Actor, aiFlags, 0x344);
PLACE(Actor, aiState, 0x348);
PLACE(Actor, aiSubState, 0x34C);
PLACE(Actor, spawnPos, 0x350);
PLACE(Actor, homeRange, 0x360);
PLACE(Actor, pad364, 0x364);
PLACE(Actor, pathGoal, 0x370);
PLACE(Actor, aiPos, 0x380);
PLACE(Actor, aiSavedPos, 0x390);
PLACE(Actor, pathId, 0x3A0);
PLACE(Actor, pathFrom, 0x3A4);
PLACE(Actor, pathTo, 0x3A8);
PLACE(Actor, patrolPoint, 0x3AC);
PLACE(Actor, arriveDistance, 0x3B0);
PLACE(Actor, dashTimer, 0x3B4);
PLACE(Actor, pauseTimer, 0x3B8);
PLACE(Actor, pauseTime, 0x3BC);
PLACE(Actor, aiCycleWait, 0x3C0);
PLACE(Actor, aiCycleActive, 0x3C4);
PLACE(Actor, f3C8, 0x3C8);
PLACE(Actor, autoBattleTimer, 0x3CC);
PLACE(Actor, aiTimer, 0x3D0);
PLACE(Actor, aiRandomTimer, 0x3D4);
PLACE(Actor, pad3D8, 0x3D8);
PLACE(Actor, autoWinCount, 0x3E0);
PLACE(Actor, treasureCount, 0x3E4);
PLACE(Actor, pendingTrigger, 0x3E8);
PLACE(Actor, aiEventId, 0x3EC);
PLACE(Actor, model, 0x3F0);
PLACE(Actor, rotations, 0x620);
PLACE(Actor, motion, 0x630);
PLACE(Actor, materialAnimCallback, 0x8C0);
PLACE(Actor, lookPose, 0x8CC);
PLACE(Actor, animPaks, 0x8D0);
PLACE(Actor, motionSet, 0x8DC);
PLACE(Actor, textureSet, 0x8E0);
PLACE(Actor, attachment, 0x8E4);
PLACE(Actor, textures, 0x8E8);
PLACE(Actor, hiShape, 0x8EC);
PLACE(Actor, hiAgain, 0x8F0);
PLACE(Actor, hiMode, 0x8F4);
PLACE(Actor, hiStep, 0x8F8);
PLACE(Actor, hiWait, 0x8FC);
PLACE(Actor, blinkApplied, 0x900);
PLACE(Actor, partFades, 0x904);
PLACE(Actor, partFadeCount, 0x908);
PLACE(Actor, effect, 0x90C);
PLACE(Actor, node, 0x910);
PLACE(Actor, link, 0x91C);
PLACE(Actor, owner, 0x928);
PLACE(Actor, nearestTarget, 0x92C);
PLACE(Actor, leader, 0x930);
PLACE(Actor, partner, 0x934);
PLACE(Actor, actions, 0x938);
PLACE(Actor, aiStates, 0x93C);
PLACE(Actor, rules, 0x940);
PLACE(Actor, altRules, 0x944);
PLACE(Actor, settings, 0x948);
PLACE(Actor, aiParams, 0x94C);
PLACE(Actor, floorScript, 0x950);
PLACE(Actor, aiScript, 0x954);
PLACE(Actor, footprintDelay, 0x958);
PLACE(Actor, groundAttr, 0x95C);
PLACE(Actor, onGround, 0x960);
PLACE(Actor, pad964, 0x964);
PLACE(Actor, groundNormal, 0x970);
PLACE(Actor, followFlags, 0x980);
PLACE(Actor, followPath, 0x984);
PLACE(Actor, followIndex, 0x988);
PLACE(Actor, followSpeed, 0x98C);
PLACE(Actor, name, 0x990);
PLACE(Actor, file, 0x9A0);
PLACE(Actor, eyeTextures, 0x9A4);
PLACE(Actor, mouthTextures, 0x9C4);
PLACE(Actor, costumePack, 0x9E4);
PLACE(Actor, costumeTextures, 0x9E8);
PLACE(Actor, glassColorId, 0xA08);
PLACE(Actor, legColorId, 0xA0C);
PLACE(Actor, accessoryFlags, 0xA10);
PLACE(Actor, accessoryArg, 0xA14);
PLACE(Actor, hiShapeShown, 0xA18);
PLACE(Actor, padA19, 0xA19);
PLACE(Actor, position, 0xA20);
PLACE(Actor, rot, 0xA30);
PLACE(Actor, prevPosition, 0xA40);
PLACE(Actor, prevRot, 0xA50);
PLACE(Actor, scale, 0xA60);
PLACE(Actor, velocity, 0xA70);
PLACE(Actor, moveFlags, 0xA80);
PLACE(Actor, turnSpeed, 0xA84);
PLACE(Actor, turnYaw, 0xA88);
PLACE(Actor, padA8C, 0xA8C);
PLACE(Actor, footRestHeight, 0xA90);
PLACE(Actor, padA94, 0xA94);
PLACE(Actor, modelVariant, 0xA9C);
PLACE(Actor, variant, 0xAA0);
PLACE(Actor, padAA4, 0xAA4);
PLACE(Actor, goal, 0xAB0);
PLACE(Actor, padAC0, 0xAC0);
PLACE(Actor, moving, 0xAD0);
PLACE(Actor, padAD1, 0xAD1);
PLACE(Actor, moveTime, 0xAD4);
PLACE(Actor, padAD8, 0xAD8);
PLACE(Actor, paletteAnims, 0xAE0);
PLACE(Actor, tintMode, 0x1B60);
PLACE(Actor, tintFrom, 0x1B64);
PLACE(Actor, tintTo, 0x1B68);
PLACE(Actor, tintTime, 0x1B6C);
PLACE(Actor, tintLength, 0x1B70);
PLACE(Actor, usedItemCategory, 0x1B74);
PLACE(Actor, usedItemId, 0x1B78);
PLACE(Actor, fieldEffectId, 0x1B7C);
PLACE(Actor, fieldEffectGroup, 0x1B80);
PLACE(Actor, usedSkill, 0x1B84);
PLACE(Actor, skillCost, 0x1B88);
PLACE(Actor, data, 0x1B8C);
PLACE(Actor, charaId, 0x1B90);
PLACE(Actor, skillTable, 0x1B94);
PLACE(Actor, freeSkills, 0x1B98);
PLACE(Actor, pad1B99, 0x1B99);
PLACE(Actor, timer, 0x1B9C);
PLACE(Actor, targetActor, 0x1BA0);
PLACE(Actor, f1BA4, 0x1BA4);
PLACE(Actor, overlayState, 0x1BA8);
PLACE(Actor, overlayMode, 0x1BAC);
PLACE(Actor, overlayFrom, 0x1BB0);
PLACE(Actor, overlayTo, 0x1BB4);
PLACE(Actor, overlayTime, 0x1BB8);
PLACE(Actor, overlayLength, 0x1BBC);
PLACE(Actor, fx, 0x1BC0);
PLACE(Actor, battleEnemyId, 0x1BC4);
PLACE(Actor, scriptMarker, 0x1BC8);
PLACE(Actor, scriptEntry, 0x1BCC);
PLACE(Actor, scriptMotion, 0x1BD0);
PLACE(Actor, drawDistance, 0x1BD4);
PLACE(Actor, baseSpeedScale, 0x1BD8);
PLACE(Actor, speedScale, 0x1BDC);
PLACE(Actor, cooldown, 0x1BE0);
PLACE(Actor, async, 0x1BE2);
PLACE(Actor, pad1BE3, 0x1BE3);
PLACE(Actor, effects, 0x1BE4);
PLACE(Actor, vtable, 0x1C04);
PLACE(Actor, pad1C08, 0x1C08);
SIZE(ActorAiParams, 0x40);
PLACE(ActorAiParams, facingArc, 0x0);
PLACE(ActorAiParams, pathRange, 0x4);
PLACE(ActorAiParams, facingArc2, 0x8);
PLACE(ActorAiParams, pathRange2, 0xC);
PLACE(ActorAiParams, f10, 0x10);
PLACE(ActorAiParams, alertTime, 0x14);
PLACE(ActorAiParams, pathRange3, 0x18);
PLACE(ActorAiParams, dashDelayMin, 0x1C);
PLACE(ActorAiParams, dashDelayMax, 0x20);
PLACE(ActorAiParams, dashChance, 0x24);
PLACE(ActorAiParams, pauseChance, 0x28);
PLACE(ActorAiParams, pauseTimeMin, 0x2C);
PLACE(ActorAiParams, pauseTimeMax, 0x30);
PLACE(ActorAiParams, pauseDelayMin, 0x34);
PLACE(ActorAiParams, pauseDelayMax, 0x38);
PLACE(ActorAiParams, pathRange4, 0x3C);
SIZE(ActorCallback, 0xC);
PLACE(ActorCallback, vtable, 0x0);
PLACE(ActorCallback, owner, 0x4);
PLACE(ActorCallback, handler, 0x8);
SIZE(ActorColor, 0x4);
PLACE(ActorColor, c, 0x0);
PLACE(ActorColor, v, 0x0);
SIZE(ActorEffect, 0xC);
PLACE(ActorEffect, data, 0x0);
PLACE(ActorEffect, list, 0x4);
PLACE(ActorEffect, pack, 0x8);
SIZE(ActorFade, 0x18);
PLACE(ActorFade, state, 0x0);
PLACE(ActorFade, from, 0x4);
PLACE(ActorFade, to, 0x8);
PLACE(ActorFade, cur, 0xC);
PLACE(ActorFade, time, 0x10);
PLACE(ActorFade, length, 0x14);
SIZE(ActorLink, 0xC);
PLACE(ActorLink, actor, 0x0);
PLACE(ActorLink, next, 0x4);
PLACE(ActorLink, prev, 0x8);
SIZE(ActorMotion, 0x290);
PLACE(ActorMotion, vtable, 0x0);
PLACE(ActorMotion, model, 0x4);
PLACE(ActorMotion, actor, 0x8);
PLACE(ActorMotion, pitch, 0xC);
PLACE(ActorMotion, yaw, 0x3C);
PLACE(ActorMotion, body, 0x6C);
PLACE(ActorMotion, pad9C, 0x9C);
PLACE(ActorMotion, ownerPos, 0xA0);
PLACE(ActorMotion, ownerRot, 0xB0);
PLACE(ActorMotion, fC0, 0xC0);
PLACE(ActorMotion, headBone, 0xD0);
PLACE(ActorMotion, bodyBone, 0x110);
PLACE(ActorMotion, bone3, 0x150);
PLACE(ActorMotion, headMatrix, 0x190);
PLACE(ActorMotion, headAngles, 0x1D0);
PLACE(ActorMotion, position, 0x1E0);
PLACE(ActorMotion, rotation, 0x1F0);
PLACE(ActorMotion, targetPoint, 0x200);
PLACE(ActorMotion, targetAngles, 0x210);
PLACE(ActorMotion, state, 0x220);
PLACE(ActorMotion, savedState, 0x224);
PLACE(ActorMotion, targetId, 0x228);
PLACE(ActorMotion, bodyTurned, 0x22C);
PLACE(ActorMotion, rangeSq, 0x230);
PLACE(ActorMotion, savedRangeSq, 0x234);
PLACE(ActorMotion, flags, 0x238);
PLACE(ActorMotion, ignoreRange, 0x23C);
PLACE(ActorMotion, hasTarget, 0x23D);
PLACE(ActorMotion, disabled, 0x23E);
PLACE(ActorMotion, savedDisabled, 0x23F);
PLACE(ActorMotion, held, 0x240);
PLACE(ActorMotion, active, 0x241);
PLACE(ActorMotion, suspended, 0x242);
PLACE(ActorMotion, pad243, 0x243);
PLACE(ActorMotion, f250, 0x250);
PLACE(ActorMotion, f254, 0x254);
PLACE(ActorMotion, f258, 0x258);
PLACE(ActorMotion, f25C, 0x25C);
PLACE(ActorMotion, f260, 0x260);
PLACE(ActorMotion, f264, 0x264);
PLACE(ActorMotion, charaId, 0x278);
PLACE(ActorMotion, motionId, 0x27C);
PLACE(ActorMotion, pendingFlags, 0x280);
PLACE(ActorMotion, motionKeys, 0x284);
SIZE(ActorRestore, 0xC);
PLACE(ActorRestore, actorId, 0x0);
PLACE(ActorRestore, level, 0x4);
PLACE(ActorRestore, who, 0x8);
SIZE(ActorRule, 0x20);
PLACE(ActorRule, buttonSet, 0x0);
PLACE(ActorRule, heldButtons, 0x4);
PLACE(ActorRule, buttons, 0x8);
PLACE(ActorRule, requiredOptions, 0xC);
PLACE(ActorRule, action, 0x10);
PLACE(ActorRule, needsFirstLockFree, 0x14);
PLACE(ActorRule, needsSecondLockFree, 0x18);
PLACE(ActorRule, costsMp, 0x1C);
SIZE(ActorSettings, 0x28);
PLACE(ActorSettings, flags, 0x0);
PLACE(ActorSettings, pushWeight, 0x4);
PLACE(ActorSettings, modelScale, 0x8);
PLACE(ActorSettings, scale, 0xC);
PLACE(ActorSettings, radius, 0x10);
PLACE(ActorSettings, width, 0x14);
PLACE(ActorSettings, hasHands, 0x18);
PLACE(ActorSettings, f1C, 0x1C);
PLACE(ActorSettings, blobShadow, 0x20);
PLACE(ActorSettings, baseModel, 0x24);
SIZE(ActorTextures, 0x20);
PLACE(ActorTextures, id, 0x0);
PLACE(ActorTextures, count, 0x4);
PLACE(ActorTextures, textures, 0x8);
PLACE(ActorTextures, fC, 0xC);
PLACE(ActorTextures, current, 0x10);
PLACE(ActorTextures, part1, 0x14);
PLACE(ActorTextures, part2, 0x18);
PLACE(ActorTextures, mode, 0x1C);
SIZE(Advice, 0xD0);
PLACE(Advice, pad0, 0x0);
PLACE(Advice, done, 0x34);
PLACE(Advice, pad35, 0x35);
PLACE(Advice, vtable, 0x44);
PLACE(Advice, mob, 0x48);
PLACE(Advice, pad4C, 0x4C);
PLACE(Advice, layout, 0x50);
PLACE(Advice, state, 0xB0);
PLACE(Advice, params, 0xC4);
PLACE(Advice, padC5, 0xC5);
SIZE(AdviceParams, 0x1);
PLACE(AdviceParams, finished, 0x0);
SIZE(AnimArcEntry, 0x80);
PLACE(AnimArcEntry, len, 0x0);
PLACE(AnimArcEntry, w, 0x4);
SIZE(AnimArcHeader, 0x20);
PLACE(AnimArcHeader, f0, 0x0);
PLACE(AnimArcHeader, count, 0x4);
PLACE(AnimArcHeader, w, 0x8);
SIZE(AnimKey, 0x4);
PLACE(AnimKey, frame, 0x0);
PLACE(AnimKey, jump, 0x2);
PLACE(AnimKey, curve, 0x3);
SIZE(AnimTiming, 0x14);
PLACE(AnimTiming, frameCount, 0x0);
PLACE(AnimTiming, frameTime, 0x4);
PLACE(AnimTiming, trackCount, 0x8);
PLACE(AnimTiming, tracks, 0xC);
PLACE(AnimTiming, flags, 0x10);
SIZE(AreaRoute, 0x54);
PLACE(AreaRoute, pad0, 0x0);
PLACE(AreaRoute, done, 0x34);
PLACE(AreaRoute, pad35, 0x35);
PLACE(AreaRoute, vtable, 0x44);
PLACE(AreaRoute, mob, 0x48);
PLACE(AreaRoute, state, 0x4C);
PLACE(AreaRoute, step, 0x50);
SIZE(AreaShape, 0x1C);
PLACE(AreaShape, flags, 0x0);
PLACE(AreaShape, shape, 0x4);
PLACE(AreaShape, fieldObj, 0x8);
PLACE(AreaShape, owner, 0xC);
PLACE(AreaShape, node, 0x10);
SIZE(AreaShapeNode, 0x8);
PLACE(AreaShapeNode, shape, 0x0);
PLACE(AreaShapeNode, next, 0x4);
SIZE(AreaTitle, 0x100);
PLACE(AreaTitle, pad0, 0x0);
PLACE(AreaTitle, done, 0x34);
PLACE(AreaTitle, pad35, 0x35);
PLACE(AreaTitle, vtable, 0x44);
PLACE(AreaTitle, pad48, 0x48);
PLACE(AreaTitle, layout, 0x50);
PLACE(AreaTitle, state, 0xB0);
PLACE(AreaTitle, index, 0xB4);
PLACE(AreaTitle, name, 0xB8);
PLACE(AreaTitle, padF8, 0xF8);
SIZE(AssetBuffer, 0x8);
PLACE(AssetBuffer, data, 0x0);
PLACE(AssetBuffer, size, 0x4);
SIZE(AssetSelection, 0x10);
PLACE(AssetSelection, group, 0x0);
PLACE(AssetSelection, level, 0x4);
PLACE(AssetSelection, value, 0x8);
PLACE(AssetSelection, unlocked, 0xC);
PLACE(AssetSelection, cleared, 0xD);
SIZE(Atrac, 0x40);
PLACE(Atrac, name, 0x0);
PLACE(Atrac, heapBuffer, 0x4);
PLACE(Atrac, bufferSize, 0x8);
PLACE(Atrac, channel, 0xC);
PLACE(Atrac, f10, 0x10);
PLACE(Atrac, atracId, 0x14);
PLACE(Atrac, volume, 0x18);
PLACE(Atrac, loop, 0x1C);
PLACE(Atrac, pad1D, 0x1D);
PLACE(Atrac, voiceId, 0x20);
PLACE(Atrac, needsData, 0x24);
PLACE(Atrac, pad25, 0x25);
PLACE(Atrac, startSamples, 0x28);
PLACE(Atrac, startIndex, 0x30);
PLACE(Atrac, binder, 0x34);
PLACE(Atrac, file, 0x38);
SIZE(AtracFile, 0x8);
PLACE(AtracFile, data, 0x0);
PLACE(AtracFile, size, 0x4);
SIZE(AttackOwner, 0x1BE4);
PLACE(AttackOwner, pad00, 0x0);
PLACE(AttackOwner, identity, 0x1B90);
PLACE(AttackOwner, attack, 0x1B94);
PLACE(AttackOwner, pad1B98, 0x1B98);
PLACE(AttackOwner, special, 0x1BE2);
SIZE(Backlog, 0x100);
PLACE(Backlog, pad0, 0x0);
PLACE(Backlog, vtable, 0x44);
PLACE(Backlog, mob, 0x48);
PLACE(Backlog, pad4C, 0x4C);
PLACE(Backlog, bar, 0x50);
PLACE(Backlog, log, 0xE0);
PLACE(Backlog, step, 0xE4);
PLACE(Backlog, state, 0xE8);
PLACE(Backlog, lastLineKind, 0xEC);
PLACE(Backlog, lineHeight, 0xF0);
PLACE(Backlog, scroll, 0xF4);
PLACE(Backlog, scrollOffset, 0xF8);
PLACE(Backlog, scrollMax, 0xFC);
SIZE(BacklogBuffer, 0x18);
PLACE(BacklogBuffer, head, 0x0);
PLACE(BacklogBuffer, capacity, 0x4);
PLACE(BacklogBuffer, count, 0x8);
PLACE(BacklogBuffer, fC, 0xC);
PLACE(BacklogBuffer, font, 0x10);
PLACE(BacklogBuffer, lines, 0x14);
SIZE(BattleBgmEntry, 0x10);
PLACE(BattleBgmEntry, value, 0x0);
PLACE(BattleBgmEntry, a, 0x4);
PLACE(BattleBgmEntry, b, 0x8);
PLACE(BattleBgmEntry, c, 0xC);
SIZE(BattleCameraData, 0x908);
PLACE(BattleCameraData, minDist, 0x0);
PLACE(BattleCameraData, maxDist, 0x4);
PLACE(BattleCameraData, y, 0x8);
PLACE(BattleCameraData, padC, 0xC);
PLACE(BattleCameraData, viewAngle1, 0x10);
PLACE(BattleCameraData, pad14, 0x14);
PLACE(BattleCameraData, viewAngle2, 0x1C);
PLACE(BattleCameraData, pad20, 0x20);
PLACE(BattleCameraData, angles, 0x28);
PLACE(BattleCameraData, roll, 0x34);
PLACE(BattleCameraData, fov, 0x38);
PLACE(BattleCameraData, moves, 0x3C);
PLACE(BattleCameraData, keys, 0x66C);
PLACE(BattleCameraData, evenView, 0x6E4);
PLACE(BattleCameraData, finishView, 0x734);
PLACE(BattleCameraData, battleKey, 0x784);
PLACE(BattleCameraData, endMoves, 0x7AC);
PLACE(BattleCameraData, shots, 0x8B4);
SIZE(BattleCameraKey, 0x28);
PLACE(BattleCameraKey, unit, 0x0);
PLACE(BattleCameraKey, part, 0x4);
PLACE(BattleCameraKey, pitch, 0x8);
PLACE(BattleCameraKey, yaw, 0xC);
PLACE(BattleCameraKey, dist, 0x10);
PLACE(BattleCameraKey, fov, 0x14);
PLACE(BattleCameraKey, offsetX, 0x18);
PLACE(BattleCameraKey, offsetY, 0x1C);
PLACE(BattleCameraKey, offsetZ, 0x20);
PLACE(BattleCameraKey, cameraRoll, 0x24);
SIZE(BattleCameraMove, 0x58);
PLACE(BattleCameraMove, from, 0x0);
PLACE(BattleCameraMove, to, 0x28);
PLACE(BattleCameraMove, mode, 0x50);
PLACE(BattleCameraMove, frames, 0x54);
SIZE(BattleCameraShot, 0x54);
PLACE(BattleCameraShot, side, 0x0);
PLACE(BattleCameraShot, part, 0x4);
PLACE(BattleCameraShot, kind, 0x8);
PLACE(BattleCameraShot, pitch, 0xC);
PLACE(BattleCameraShot, yaw, 0x10);
PLACE(BattleCameraShot, dist, 0x14);
PLACE(BattleCameraShot, fov, 0x18);
PLACE(BattleCameraShot, offsetX, 0x1C);
PLACE(BattleCameraShot, offsetY, 0x20);
PLACE(BattleCameraShot, offsetZ, 0x24);
PLACE(BattleCameraShot, freezeFrames, 0x28);
PLACE(BattleCameraShot, delay, 0x2C);
PLACE(BattleCameraShot, frames, 0x30);
PLACE(BattleCameraShot, dollyStart, 0x34);
PLACE(BattleCameraShot, mode, 0x38);
PLACE(BattleCameraShot, endDist, 0x3C);
PLACE(BattleCameraShot, dollyFrames, 0x40);
PLACE(BattleCameraShot, orbitStart, 0x44);
PLACE(BattleCameraShot, f48, 0x48);
PLACE(BattleCameraShot, orbitAngle, 0x4C);
PLACE(BattleCameraShot, orbitFrames, 0x50);
SIZE(BattleCameraView, 0x50);
PLACE(BattleCameraView, minDist, 0x0);
PLACE(BattleCameraView, maxDist, 0x4);
PLACE(BattleCameraView, y, 0x8);
PLACE(BattleCameraView, angles, 0xC);
PLACE(BattleCameraView, roll, 0x18);
PLACE(BattleCameraView, fov, 0x1C);
PLACE(BattleCameraView, pad20, 0x20);
PLACE(BattleCameraView, freezeFrames, 0x40);
PLACE(BattleCameraView, endDelay, 0x44);
PLACE(BattleCameraView, pad48, 0x48);
SIZE(BattleEffectLoader, 0x3B0);
PLACE(BattleEffectLoader, pad00, 0x0);
PLACE(BattleEffectLoader, unitIds, 0x8);
PLACE(BattleEffectLoader, pad18, 0x18);
PLACE(BattleEffectLoader, unitVariants, 0x58);
PLACE(BattleEffectLoader, fieldId, 0x68);
PLACE(BattleEffectLoader, pad6C, 0x6C);
PLACE(BattleEffectLoader, paths, 0x8C);
PLACE(BattleEffectLoader, state, 0x38C);
PLACE(BattleEffectLoader, fields, 0x390);
PLACE(BattleEffectLoader, fieldSlot, 0x39C);
PLACE(BattleEffectLoader, baseFieldSlot, 0x3A0);
PLACE(BattleEffectLoader, houguFieldIds, 0x3A4);
PLACE(BattleEffectLoader, commonLoaded, 0x3AC);
PLACE(BattleEffectLoader, houguFieldsLoaded, 0x3AD);
SIZE(BattleEffectPath, 0x80);
PLACE(BattleEffectPath, name, 0x0);
PLACE(BattleEffectPath, path, 0x40);
SIZE(BattleEffectPaths, 0x300);
PLACE(BattleEffectPaths, first, 0x0);
PLACE(BattleEffectPaths, second, 0x80);
PLACE(BattleEffectPaths, entries, 0x100);
SIZE(BattleFade, 0x18);
PLACE(BattleFade, length, 0x0);
PLACE(BattleFade, time, 0x4);
PLACE(BattleFade, from, 0x8);
PLACE(BattleFade, to, 0xC);
PLACE(BattleFade, color, 0x10);
PLACE(BattleFade, blend, 0x14);
SIZE(BattleHud, 0xAF0);
PLACE(BattleHud, cmdLayout, 0x0);
PLACE(BattleHud, supportLayout, 0x60);
PLACE(BattleHud, damageLayouts, 0xC0);
PLACE(BattleHud, resultLayout, 0x180);
PLACE(BattleHud, evenLayout, 0x1E0);
PLACE(BattleHud, recoveryLayouts, 0x240);
PLACE(BattleHud, turnLimitLayout, 0x300);
PLACE(BattleHud, vsLayout, 0x360);
PLACE(BattleHud, l3C0, 0x3C0);
PLACE(BattleHud, l420, 0x420);
PLACE(BattleHud, helpLayout, 0x480);
PLACE(BattleHud, damageSurfaces, 0x4E0);
PLACE(BattleHud, resultFade, 0x580);
PLACE(BattleHud, messageFade, 0x5B0);
PLACE(BattleHud, dialog, 0x5E0);
PLACE(BattleHud, text, 0x710);
PLACE(BattleHud, f71C, 0x71C);
PLACE(BattleHud, pad71D, 0x71D);
PLACE(BattleHud, helpFrame, 0x720);
PLACE(BattleHud, helpSide, 0x724);
PLACE(BattleHud, helpPart, 0x728);
PLACE(BattleHud, f72C, 0x72C);
PLACE(BattleHud, message, 0x730);
PLACE(BattleHud, f734, 0x734);
PLACE(BattleHud, messageStep, 0x738);
PLACE(BattleHud, messageFrames, 0x73C);
PLACE(BattleHud, cmdPanelKind, 0x740);
PLACE(BattleHud, cmdPanelVisible, 0x744);
PLACE(BattleHud, resultVisible, 0x745);
PLACE(BattleHud, evenVisible, 0x748);
PLACE(BattleHud, damageMarkers, 0x74C);
PLACE(BattleHud, recoveryMarkers, 0x78C);
PLACE(BattleHud, blinkOn, 0x7CC);
PLACE(BattleHud, blinkTimer, 0x7D4);
PLACE(BattleHud, lastActionIdx, 0x7E8);
PLACE(BattleHud, supportFlags, 0x7EC);
PLACE(BattleHud, cmdPanelShown, 0x7F0);
PLACE(BattleHud, supportKind, 0x7F4);
PLACE(BattleHud, supportCursor, 0x7F8);
PLACE(BattleHud, supportRow, 0x804);
PLACE(BattleHud, supportSkillSlot, 0x810);
PLACE(BattleHud, helpVisible, 0x814);
PLACE(BattleHud, foeCmdCount, 0x818);
PLACE(BattleHud, revealIndex, 0x81C);
PLACE(BattleHud, revealFrames, 0x820);
PLACE(BattleHud, revealing, 0x838);
PLACE(BattleHud, cmdPanelFlags, 0x83C);
PLACE(BattleHud, resultLevel, 0x840);
PLACE(BattleHud, resultExp, 0x844);
PLACE(BattleHud, resultMoney, 0x848);
PLACE(BattleHud, dropCategory, 0x84C);
PLACE(BattleHud, dropItem, 0x850);
PLACE(BattleHud, f854, 0x854);
PLACE(BattleHud, f858, 0x858);
PLACE(BattleHud, resultState, 0x85C);
PLACE(BattleHud, resultFrame, 0x860);
PLACE(BattleHud, resultPage, 0x864);
PLACE(BattleHud, resultSkipped, 0x868);
PLACE(BattleHud, newSkill, 0x86C);
PLACE(BattleHud, skillCount, 0x870);
PLACE(BattleHud, levelUps, 0x874);
PLACE(BattleHud, prevLevel, 0x878);
PLACE(BattleHud, prevMasterMaxMp, 0x87C);
PLACE(BattleHud, prevMaxHp, 0x880);
PLACE(BattleHud, prevMaxMp, 0x884);
PLACE(BattleHud, oldParamPoints, 0x888);
PLACE(BattleHud, logLevel, 0x88C);
PLACE(BattleHud, logFrame, 0x890);
PLACE(BattleHud, logId, 0x894);
PLACE(BattleHud, logSlots, 0x898);
PLACE(BattleHud, supportMarks, 0x8C0);
PLACE(BattleHud, logTurns, 0x8F0);
PLACE(BattleHud, cmdPanelOpen, 0x908);
PLACE(BattleHud, pad909, 0x909);
PLACE(BattleHud, vsStep, 0x90C);
PLACE(BattleHud, vsLoaded, 0x910);
PLACE(BattleHud, pad911, 0x911);
PLACE(BattleHud, indicator, 0x920);
PLACE(BattleHud, scrollBar, 0x980);
PLACE(BattleHud, scrollStates, 0xA10);
PLACE(BattleHud, cmdPanelRequest, 0xAD0);
PLACE(BattleHud, logFadeFrame, 0xAD4);
PLACE(BattleHud, logFadeState, 0xAD8);
PLACE(BattleHud, turnCountVisible, 0xADC);
PLACE(BattleHud, resultTimer, 0xAE0);
PLACE(BattleHud, padAE4, 0xAE4);
SIZE(BattleLogRequest, 0xC);
PLACE(BattleLogRequest, kind, 0x0);
PLACE(BattleLogRequest, chain, 0x4);
PLACE(BattleLogRequest, chainIndex, 0x8);
SIZE(BattleMem, 0x10);
PLACE(BattleMem, data, 0x0);
PLACE(BattleMem, size, 0x4);
PLACE(BattleMem, used, 0x8);
PLACE(BattleMem, flags, 0xC);
SIZE(BattleParam, 0x8C);
PLACE(BattleParam, battleId, 0x0);
PLACE(BattleParam, flags, 0x4);
PLACE(BattleParam, slotIds, 0x8);
PLACE(BattleParam, paramIds, 0x18);
PLACE(BattleParam, paramOffsets, 0x28);
PLACE(BattleParam, f38, 0x38);
PLACE(BattleParam, modelVariants, 0x48);
PLACE(BattleParam, costumes, 0x58);
PLACE(BattleParam, battleArea, 0x68);
PLACE(BattleParam, turnLimit, 0x6C);
PLACE(BattleParam, outcome, 0x70);
PLACE(BattleParam, actionCount, 0x74);
PLACE(BattleParam, perfectFlags, 0x78);
PLACE(BattleParam, unitParams, 0x7C);
SIZE(BattlePattern, 0x64);
PLACE(BattlePattern, supportCmd, 0x0);
PLACE(BattlePattern, supportAction, 0x4);
PLACE(BattlePattern, supportRate, 0x8);
PLACE(BattlePattern, commands, 0xC);
PLACE(BattlePattern, rates, 0x24);
PLACE(BattlePattern, cond, 0x3C);
PLACE(BattlePattern, weight, 0x5C);
PLACE(BattlePattern, priority, 0x60);
SIZE(BattleProp, 0x10);
PLACE(BattleProp, model, 0x0);
PLACE(BattleProp, motions, 0x4);
PLACE(BattleProp, motionIndex, 0x8);
PLACE(BattleProp, updated, 0xC);
PLACE(BattleProp, visible, 0xD);
SIZE(BattleResultInfo, 0x1C);
PLACE(BattleResultInfo, level, 0x0);
PLACE(BattleResultInfo, exp, 0x4);
PLACE(BattleResultInfo, money, 0x8);
PLACE(BattleResultInfo, dropCategory, 0xC);
PLACE(BattleResultInfo, dropItem, 0x10);
PLACE(BattleResultInfo, dropCount, 0x14);
PLACE(BattleResultInfo, kind, 0x18);
SIZE(BattleSide, 0x10C);
PLACE(BattleSide, cmd, 0x0);
PLACE(BattleSide, lastCmds, 0x18);
PLACE(BattleSide, used, 0x30);
PLACE(BattleSide, hiddenRolls, 0x36);
PLACE(BattleSide, paralyzed, 0x3C);
PLACE(BattleSide, freeCmds, 0x42);
PLACE(BattleSide, pickedCmd, 0x48);
PLACE(BattleSide, cmdCount, 0x4C);
PLACE(BattleSide, mpUsed, 0x50);
PLACE(BattleSide, pattern, 0x54);
PLACE(BattleSide, houguCount, 0xB8);
PLACE(BattleSide, action, 0xBC);
PLACE(BattleSide, acting, 0xC0);
PLACE(BattleSide, skillUsed, 0xC1);
PLACE(BattleSide, prevSkillUsed, 0xC7);
PLACE(BattleSide, padCD, 0xCD);
PLACE(BattleSide, chainCount, 0xD0);
PLACE(BattleSide, chainPos, 0xD4);
PLACE(BattleSide, extraAttackCount, 0xD8);
PLACE(BattleSide, results, 0xDC);
PLACE(BattleSide, startHp, 0xF4);
PLACE(BattleSide, supportAction, 0xF8);
PLACE(BattleSide, support, 0xFC);
SIZE(BattleSideCopy, 0x10C);
SIZE(BattleUnit, 0x1390);
PLACE(BattleUnit, actor, 0x0);
PLACE(BattleUnit, foe, 0x4);
PLACE(BattleUnit, master, 0x8);
PLACE(BattleUnit, servant, 0xC);
PLACE(BattleUnit, prop, 0x10);
PLACE(BattleUnit, side, 0x14);
PLACE(BattleUnit, kind, 0x18);
PLACE(BattleUnit, charaId, 0x1C);
PLACE(BattleUnit, role, 0x20);
PLACE(BattleUnit, baseId, 0x24);
PLACE(BattleUnit, pad28, 0x28);
PLACE(BattleUnit, position, 0x30);
PLACE(BattleUnit, rotation, 0x40);
PLACE(BattleUnit, state, 0x50);
PLACE(BattleUnit, lastState, 0x54);
PLACE(BattleUnit, skill, 0x58);
PLACE(BattleUnit, params, 0x5C);
PLACE(BattleUnit, frame, 0x98);
PLACE(BattleUnit, motionId, 0x9C);
PLACE(BattleUnit, moveStart, 0xA0);
PLACE(BattleUnit, moveTarget, 0xB0);
PLACE(BattleUnit, moveTime, 0xC0);
PLACE(BattleUnit, moveLength, 0xC4);
PLACE(BattleUnit, turnTarget, 0xC8);
PLACE(BattleUnit, turnMode, 0xCC);
PLACE(BattleUnit, turnPoint, 0xD0);
PLACE(BattleUnit, turnStep, 0xE0);
PLACE(BattleUnit, foeIndex, 0xE4);
PLACE(BattleUnit, pendingEntries, 0xE8);
PLACE(BattleUnit, hitDamage, 0xEC);
PLACE(BattleUnit, hitAction, 0xF0);
PLACE(BattleUnit, hitSource, 0xF4);
PLACE(BattleUnit, hitSound, 0xF8);
PLACE(BattleUnit, hitBone, 0xFC);
PLACE(BattleUnit, hitEffect, 0x100);
PLACE(BattleUnit, hitCmdKind, 0x104);
PLACE(BattleUnit, hitExtra, 0x108);
PLACE(BattleUnit, actionFlags, 0x10C);
PLACE(BattleUnit, fadeFlags, 0x110);
PLACE(BattleUnit, fadeFrame, 0x114);
PLACE(BattleUnit, fadeFrames, 0x118);
PLACE(BattleUnit, fadeKind, 0x11C);
PLACE(BattleUnit, totalDamage, 0x120);
PLACE(BattleUnit, uses, 0x124);
PLACE(BattleUnit, f128, 0x128);
PLACE(BattleUnit, pad12C, 0x12C);
PLACE(BattleUnit, speed, 0x130);
PLACE(BattleUnit, frames, 0x134);
PLACE(BattleUnit, held, 0x138);
PLACE(BattleUnit, turnDamage, 0x13C);
PLACE(BattleUnit, ailmentFlags, 0x140);
PLACE(BattleUnit, ailmentKind, 0x144);
PLACE(BattleUnit, ailmentTurns, 0x148);
PLACE(BattleUnit, ailmentValue, 0x14C);
PLACE(BattleUnit, ailmentStacks, 0x150);
PLACE(BattleUnit, ailmentSource, 0x154);
PLACE(BattleUnit, statusTypes, 0x15C);
PLACE(BattleUnit, statusValues, 0x16C);
PLACE(BattleUnit, stunTurns, 0x17C);
PLACE(BattleUnit, effects, 0x180);
PLACE(BattleUnit, effectIds, 0x1D4);
PLACE(BattleUnit, effectTypes, 0x5A8);
PLACE(BattleUnit, effectAmounts, 0x97C);
PLACE(BattleUnit, effectTurns, 0xD50);
PLACE(BattleUnit, actionAtk, 0x1124);
PLACE(BattleUnit, script, 0x1128);
PLACE(BattleUnit, actions, 0x112C);
PLACE(BattleUnit, skills, 0x1130);
PLACE(BattleUnit, items, 0x1134);
PLACE(BattleUnit, actionTimes, 0x1138);
PLACE(BattleUnit, reactFlags, 0x113C);
PLACE(BattleUnit, condFlags, 0x1140);
PLACE(BattleUnit, chargeLevel, 0x1144);
PLACE(BattleUnit, pad1148, 0x1148);
PLACE(BattleUnit, savedPosition, 0x1150);
PLACE(BattleUnit, positionSaved, 0x1160);
PLACE(BattleUnit, pad1161, 0x1161);
PLACE(BattleUnit, pad1164, 0x1164);
PLACE(BattleUnit, effectMatrix, 0x1170);
PLACE(BattleUnit, pad1174, 0x1174);
PLACE(BattleUnit, infoRank, 0x11B0);
PLACE(BattleUnit, houguCond1, 0x11B4);
PLACE(BattleUnit, houguJoin1, 0x11B8);
PLACE(BattleUnit, houguCond2, 0x11BC);
PLACE(BattleUnit, houguJoin2, 0x11C0);
PLACE(BattleUnit, houguCond3, 0x11C4);
PLACE(BattleUnit, houguValue1, 0x11C8);
PLACE(BattleUnit, houguValue2, 0x11CC);
PLACE(BattleUnit, houguValue3, 0x11D0);
PLACE(BattleUnit, patterns, 0x11D4);
PLACE(BattleUnit, shotEvents, 0x11D8);
PLACE(BattleUnit, shakeEvents, 0x11DC);
PLACE(BattleUnit, showEvents, 0x11E0);
PLACE(BattleUnit, visible, 0x11E4);
PLACE(BattleUnit, pad11E5, 0x11E5);
PLACE(BattleUnit, freezeEvents, 0x11E8);
PLACE(BattleUnit, slowEvents, 0x11EC);
PLACE(BattleUnit, effectEvents, 0x11F0);
PLACE(BattleUnit, rollEvents, 0x11F4);
PLACE(BattleUnit, fovEvents, 0x11F8);
PLACE(BattleUnit, nearEvents, 0x11FC);
PLACE(BattleUnit, farEvents, 0x1200);
PLACE(BattleUnit, handEvents, 0x1204);
PLACE(BattleUnit, weaponEvents, 0x1208);
PLACE(BattleUnit, faceEvents, 0x120C);
PLACE(BattleUnit, blinkEvents, 0x1210);
PLACE(BattleUnit, damageNumberEvents, 0x1214);
PLACE(BattleUnit, fieldEvents, 0x1218);
PLACE(BattleUnit, screenFadeEvents, 0x121C);
PLACE(BattleUnit, holdEvents, 0x1220);
PLACE(BattleUnit, fieldFadeEvents, 0x1224);
PLACE(BattleUnit, fadeEvents, 0x1228);
PLACE(BattleUnit, actionVoiceEvents, 0x122C);
PLACE(BattleUnit, moveEvents, 0x1230);
PLACE(BattleUnit, zoomEvents, 0x1234);
PLACE(BattleUnit, shiftEvents, 0x1238);
PLACE(BattleUnit, bloomEvents, 0x123C);
PLACE(BattleUnit, textEvents, 0x1240);
PLACE(BattleUnit, propShowEvents, 0x1244);
PLACE(BattleUnit, propVisible, 0x1248);
PLACE(BattleUnit, ready, 0x1249);
PLACE(BattleUnit, pad124A, 0x124A);
PLACE(BattleUnit, hitCount, 0x124C);
PLACE(BattleUnit, damageTotal, 0x1250);
PLACE(BattleUnit, hitFlags, 0x1254);
PLACE(BattleUnit, chainRateBonus, 0x1258);
PLACE(BattleUnit, messages, 0x125C);
PLACE(BattleUnit, skillHitFrame, 0x1260);
PLACE(BattleUnit, skillHitSource, 0x1264);
PLACE(BattleUnit, skillHitSound, 0x1268);
PLACE(BattleUnit, skillHitBone, 0x126C);
PLACE(BattleUnit, skillHitEffect, 0x1270);
PLACE(BattleUnit, skillHitAddsEffect, 0x1274);
PLACE(BattleUnit, skillHitAction, 0x1278);
PLACE(BattleUnit, pad127C, 0x127C);
PLACE(BattleUnit, skillHitPosition, 0x1280);
PLACE(BattleUnit, skillHitApplies, 0x1290);
PLACE(BattleUnit, skillHitMode, 0x1291);
PLACE(BattleUnit, pad1292, 0x1292);
PLACE(BattleUnit, houguUses, 0x12A0);
PLACE(BattleUnit, support, 0x12A4);
PLACE(BattleUnit, pending, 0x12E8);
PLACE(BattleUnit, camBank, 0x12EC);
PLACE(BattleUnit, houguPack, 0x12F0);
PLACE(BattleUnit, pad12F4, 0x12F4);
PLACE(BattleUnit, layout, 0x1300);
PLACE(BattleUnit, active, 0x1360);
PLACE(BattleUnit, pad1361, 0x1361);
PLACE(BattleUnit, hasTickResult, 0x1364);
PLACE(BattleUnit, pad1365, 0x1365);
PLACE(BattleUnit, tickDamage, 0x1368);
PLACE(BattleUnit, tickMpLoss, 0x136C);
PLACE(BattleUnit, tickRecovery, 0x1370);
PLACE(BattleUnit, downed, 0x1374);
PLACE(BattleUnit, files, 0x1378);
PLACE(BattleUnit, effectHandles, 0x137C);
PLACE(BattleUnit, fieldLink, 0x1380);
PLACE(BattleUnit, patternIndex, 0x1384);
PLACE(BattleUnit, pad1388, 0x1388);
SIZE(BattleUnitArray, 0x10);
PLACE(BattleUnitArray, u, 0x0);
SIZE(Beginning, 0x54);
PLACE(Beginning, pad0, 0x0);
PLACE(Beginning, done, 0x34);
PLACE(Beginning, pad35, 0x35);
PLACE(Beginning, vtable, 0x44);
PLACE(Beginning, mob, 0x48);
PLACE(Beginning, state, 0x4C);
PLACE(Beginning, step, 0x50);
SIZE(BgAnimPartEntry, 0x260);
PLACE(BgAnimPartEntry, model, 0x0);
PLACE(BgAnimPartEntry, index, 0x4);
PLACE(BgAnimPartEntry, flags, 0x8);
PLACE(BgAnimPartEntry, alpha, 0xC);
PLACE(BgAnimPartEntry, rotationY, 0x10);
PLACE(BgAnimPartEntry, pad14, 0x14);
PLACE(BgAnimPartEntry, position, 0x20);
PLACE(BgAnimPartEntry, f2C, 0x2C);
PLACE(BgAnimPartEntry, modelData, 0x30);
SIZE(BgField, 0x200);
PLACE(BgField, id, 0x0);
PLACE(BgField, flags, 0x4);
PLACE(BgField, models, 0x8);
PLACE(BgField, map, 0xC);
PLACE(BgField, partCollisions, 0x10);
PLACE(BgField, collision, 0x14);
PLACE(BgField, shadowCollision, 0x18);
PLACE(BgField, shadowSeen, 0x1C);
PLACE(BgField, collisionList, 0x20);
PLACE(BgField, design, 0x80);
PLACE(BgField, navigation, 0x84);
PLACE(BgField, fogEnabled, 0x88);
PLACE(BgField, fogColor, 0x8C);
PLACE(BgField, fogNear, 0x90);
PLACE(BgField, fogFar, 0x94);
PLACE(BgField, pad98, 0x98);
PLACE(BgField, light, 0xA0);
PLACE(BgField, wave, 0xE0);
PLACE(BgField, padE4, 0xE4);
PLACE(BgField, dungeonAnimTime, 0xEC);
PLACE(BgField, dungeonAnimStep, 0xF0);
PLACE(BgField, padF4, 0xF4);
PLACE(BgField, poisonRate, 0x104);
PLACE(BgField, palettes, 0x110);
PLACE(BgField, mainModels, 0x138);
PLACE(BgField, mainModelsEnd, 0x13C);
PLACE(BgField, pad140, 0x140);
PLACE(BgField, frontModels, 0x144);
PLACE(BgField, frontModelsEnd, 0x148);
PLACE(BgField, pad14C, 0x14C);
PLACE(BgField, partList, 0x150);
PLACE(BgField, partListEnd, 0x154);
PLACE(BgField, pad158, 0x158);
PLACE(BgField, animPartList, 0x15C);
PLACE(BgField, animPartListEnd, 0x160);
PLACE(BgField, pad164, 0x164);
PLACE(BgField, paletteFrom, 0x174);
PLACE(BgField, paletteTo, 0x178);
PLACE(BgField, paletteTime, 0x17C);
PLACE(BgField, paletteDuration, 0x180);
PLACE(BgField, paletteFadeActive, 0x184);
PLACE(BgField, pad185, 0x185);
PLACE(BgField, colorFrom, 0x188);
PLACE(BgField, colorTo, 0x18C);
PLACE(BgField, colorTime, 0x190);
PLACE(BgField, colorDuration, 0x194);
PLACE(BgField, colorFadeActive, 0x198);
PLACE(BgField, pad199, 0x199);
PLACE(BgField, baseAmbient, 0x19C);
PLACE(BgField, modelCount, 0x1A0);
PLACE(BgField, dungeonLevel, 0x1A4);
PLACE(BgField, fieldLevel, 0x1A8);
PLACE(BgField, residentKind, 0x1AC);
PLACE(BgField, pad1B0, 0x1B0);
PLACE(BgField, trapEnterSub, 0x1B4);
PLACE(BgField, trapLeaveSub, 0x1B8);
PLACE(BgField, scriptCode, 0x1BC);
PLACE(BgField, pakPath, 0x1C0);
SIZE(BgFieldModel, 0x6C0);
PLACE(BgFieldModel, flags, 0x0);
PLACE(BgFieldModel, pad4, 0x4);
PLACE(BgFieldModel, model, 0x10);
PLACE(BgFieldModel, uvAnim, 0x240);
PLACE(BgFieldModel, colorAnim, 0x264);
PLACE(BgFieldModel, f268, 0x268);
PLACE(BgFieldModel, motion, 0x26C);
PLACE(BgFieldModel, motionId, 0x270);
PLACE(BgFieldModel, materialAnim, 0x274);
PLACE(BgFieldModel, paletteAnim, 0x280);
PLACE(BgFieldModel, fadeActive, 0x6A0);
PLACE(BgFieldModel, fadeDuration, 0x6A4);
PLACE(BgFieldModel, fadeTime, 0x6A8);
PLACE(BgFieldModel, fadeFrom, 0x6AC);
PLACE(BgFieldModel, fadeTo, 0x6B0);
PLACE(BgFieldModel, color, 0x6B4);
PLACE(BgFieldModel, pad6B8, 0x6B8);
SIZE(BgFieldPalette, 0x8);
PLACE(BgFieldPalette, entries, 0x0);
PLACE(BgFieldPalette, count, 0x4);
SIZE(BgLight, 0x40);
PLACE(BgLight, lightBox, 0x0);
PLACE(BgLight, enabled, 0x4);
PLACE(BgLight, pad8, 0x8);
PLACE(BgLight, direction, 0x10);
PLACE(BgLight, position, 0x20);
PLACE(BgLight, shadowColor, 0x30);
PLACE(BgLight, pad34, 0x34);
SIZE(BgPartEntry, 0x30);
PLACE(BgPartEntry, model, 0x0);
PLACE(BgPartEntry, index, 0x4);
PLACE(BgPartEntry, flags, 0x8);
PLACE(BgPartEntry, alpha, 0xC);
PLACE(BgPartEntry, rotationY, 0x10);
PLACE(BgPartEntry, pad14, 0x14);
PLACE(BgPartEntry, position, 0x20);
PLACE(BgPartEntry, f2C, 0x2C);
SIZE(Binder, 0x2C);
PLACE(Binder, binder, 0x0);
PLACE(Binder, work, 0x4);
PLACE(Binder, workSize, 0x8);
PLACE(Binder, bindId, 0xC);
PLACE(Binder, f10, 0x10);
PLACE(Binder, bindState, 0x14);
PLACE(Binder, switching, 0x18);
PLACE(Binder, switchState, 0x1C);
PLACE(Binder, usesSaved, 0x20);
PLACE(Binder, pad21, 0x21);
PLACE(Binder, errorKind, 0x24);
PLACE(Binder, errorShown, 0x28);
PLACE(Binder, usesNotice, 0x29);
PLACE(Binder, pad2A, 0x2A);
SIZE(BlockCell, 0x1C);
PLACE(BlockCell, count, 0x0);
PLACE(BlockCell, indices, 0x4);
SIZE(BlockHeap, 0x64);
PLACE(BlockHeap, size, 0x0);
PLACE(BlockHeap, isExternal, 0x4);
PLACE(BlockHeap, freeSize, 0x8);
PLACE(BlockHeap, head, 0xC);
PLACE(BlockHeap, current, 0x60);
SIZE(BlockHeapBlock, 0x54);
PLACE(BlockHeapBlock, guard, 0x0);
PLACE(BlockHeapBlock, size, 0x10);
PLACE(BlockHeapBlock, magic, 0x14);
PLACE(BlockHeapBlock, flags, 0x15);
PLACE(BlockHeapBlock, name, 0x16);
PLACE(BlockHeapBlock, owner, 0x48);
PLACE(BlockHeapBlock, next, 0x4C);
PLACE(BlockHeapBlock, prev, 0x50);
SIZE(BoneModel, 0x164);
PLACE(BoneModel, pad00, 0x0);
PLACE(BoneModel, bone, 0xEC);
PLACE(BoneModel, actor, 0xF0);
PLACE(BoneModel, padF4, 0xF4);
PLACE(BoneModel, f160, 0x160);
SIZE(BoneRotation, 0x10);
PLACE(BoneRotation, x, 0x0);
PLACE(BoneRotation, y, 0x4);
PLACE(BoneRotation, z, 0x8);
PLACE(BoneRotation, padC, 0xC);
SIZE(BoneTransform, 0x40);
PLACE(BoneTransform, matrix, 0x0);
PLACE(BoneTransform, parts, 0x0);
SIZE(BoneTween, 0x50);
PLACE(BoneTween, mode, 0x0);
PLACE(BoneTween, time, 0x4);
PLACE(BoneTween, duration, 0x8);
PLACE(BoneTween, padC, 0xC);
PLACE(BoneTween, from, 0x10);
PLACE(BoneTween, to, 0x20);
PLACE(BoneTween, step, 0x30);
PLACE(BoneTween, current, 0x40);
SIZE(BoneTweens, 0x100);
PLACE(BoneTweens, f0, 0x0);
PLACE(BoneTweens, pad4, 0x4);
PLACE(BoneTweens, position, 0x10);
PLACE(BoneTweens, scale, 0x60);
PLACE(BoneTweens, rotation, 0xB0);
SIZE(Bpt, 0x60);
PLACE(Bpt, pad0, 0x0);
PLACE(Bpt, done, 0x34);
PLACE(Bpt, pad35, 0x35);
PLACE(Bpt, vtable, 0x44);
PLACE(Bpt, state, 0x48);
PLACE(Bpt, tileCount, 0x4C);
PLACE(Bpt, alpha, 0x50);
PLACE(Bpt, fadeFrame, 0x54);
PLACE(Bpt, icon, 0x58);
PLACE(Bpt, text, 0x5C);
SIZE(BustName, 0xC);
PLACE(BustName, id, 0x0);
PLACE(BustName, name, 0x4);
PLACE(BustName, x, 0x8);
SIZE(ByteFlag, 0x1);
PLACE(ByteFlag, v, 0x0);
SIZE(CamAnim, 0x8C);
PLACE(CamAnim, position, 0x0);
PLACE(CamAnim, look, 0x24);
PLACE(CamAnim, rotation, 0x48);
PLACE(CamAnim, fov, 0x6C);
PLACE(CamAnim, roll, 0x78);
PLACE(CamAnim, length, 0x84);
PLACE(CamAnim, flags, 0x88);
SIZE(CamBank, 0xC);
PLACE(CamBank, file, 0x0);
PLACE(CamBank, items, 0x4);
PLACE(CamBank, count, 0x8);
SIZE(CamBankEntry, 0x8);
PLACE(CamBankEntry, anim, 0x0);
PLACE(CamBankEntry, id, 0x4);
SIZE(CamKey, 0x8);
PLACE(CamKey, time, 0x0);
PLACE(CamKey, value, 0x4);
SIZE(CamTrack, 0xC);
PLACE(CamTrack, end, 0x0);
PLACE(CamTrack, count, 0x4);
PLACE(CamTrack, keys, 0x8);
SIZE(Camera, 0x2D0);
PLACE(Camera, dirty, 0x0);
PLACE(Camera, left, 0x4);
PLACE(Camera, top, 0x8);
PLACE(Camera, width, 0xC);
PLACE(Camera, height, 0x10);
PLACE(Camera, fov, 0x14);
PLACE(Camera, zNear, 0x18);
PLACE(Camera, zFar, 0x1C);
PLACE(Camera, eye, 0x20);
PLACE(Camera, target, 0x30);
PLACE(Camera, up, 0x40);
PLACE(Camera, roll, 0x50);
PLACE(Camera, pad54, 0x54);
PLACE(Camera, projection, 0x60);
PLACE(Camera, view, 0xA0);
PLACE(Camera, inverseRotation, 0xE0);
PLACE(Camera, listenerMatrix, 0x120);
PLACE(Camera, frustumCorners, 0x160);
PLACE(Camera, frustumPlanes, 0x1E0);
PLACE(Camera, pad240, 0x240);
PLACE(Camera, viewportX, 0x260);
PLACE(Camera, viewportY, 0x264);
PLACE(Camera, viewportWidth, 0x268);
PLACE(Camera, viewportHeight, 0x26C);
PLACE(Camera, offsetX, 0x270);
PLACE(Camera, offsetY, 0x274);
PLACE(Camera, pad278, 0x278);
PLACE(Camera, originWidth, 0x280);
PLACE(Camera, originHeight, 0x284);
PLACE(Camera, pad288, 0x288);
PLACE(Camera, f290, 0x290);
PLACE(Camera, f2A0, 0x2A0);
PLACE(Camera, f2B0, 0x2B0);
PLACE(Camera, f2B4, 0x2B4);
PLACE(Camera, pad2B8, 0x2B8);
PLACE(Camera, f2C0, 0x2C0);
PLACE(Camera, f2C4, 0x2C4);
PLACE(Camera, f2C8, 0x2C8);
PLACE(Camera, pad2CC, 0x2CC);
SIZE(CameraParams, 0x6C);
PLACE(CameraParams, fieldDistance, 0x0);
PLACE(CameraParams, fieldEyeHeight, 0x4);
PLACE(CameraParams, fieldTargetHeight, 0x8);
PLACE(CameraParams, fieldTurnSpeed, 0xC);
PLACE(CameraParams, fieldFov, 0x10);
PLACE(CameraParams, dungeonDistance, 0x14);
PLACE(CameraParams, dungeonEyeHeight, 0x18);
PLACE(CameraParams, dungeonTargetHeight, 0x1C);
PLACE(CameraParams, dungeonTurnSpeed, 0x20);
PLACE(CameraParams, dungeonFov, 0x24);
PLACE(CameraParams, pad28, 0x28);
PLACE(CameraParams, resultDigits, 0x2C);
SIZE(CharTable, 0xC);
PLACE(CharTable, entries, 0x0);
PLACE(CharTable, count, 0x4);
PLACE(CharTable, vtable, 0x8);
SIZE(CharTableRow, 0x8);
PLACE(CharTableRow, data, 0x0);
PLACE(CharTableRow, count, 0x4);
SIZE(CharaAnim, 0xC);
PLACE(CharaAnim, data, 0x0);
PLACE(CharaAnim, f4, 0x4);
PLACE(CharaAnim, flags, 0x8);
SIZE(CharaAnimPaks, 0xC);
PLACE(CharaAnimPaks, file, 0x0);
PLACE(CharaAnimPaks, anims, 0x4);
PLACE(CharaAnimPaks, count, 0x8);
SIZE(CharaFlagEntry, 0x8);
PLACE(CharaFlagEntry, id, 0x0);
PLACE(CharaFlagEntry, value, 0x4);
SIZE(CharaPackBlock, 0x8);
PLACE(CharaPackBlock, words, 0x0);
SIZE(CharaPackEntry, 0xC0);
PLACE(CharaPackEntry, fields, 0x0);
PLACE(CharaPackEntry, blocks, 0x0);
SIZE(CharaPackInfo, 0xC0);
PLACE(CharaPackInfo, data, 0x0);
PLACE(CharaPackInfo, obj, 0x4);
PLACE(CharaPackInfo, name, 0x8);
PLACE(CharaPackInfo, alias, 0x28);
PLACE(CharaPackInfo, role, 0x48);
PLACE(CharaPackInfo, pad4C, 0x4C);
PLACE(CharaPackInfo, position, 0x50);
PLACE(CharaPackInfo, rotation, 0x60);
PLACE(CharaPackInfo, state, 0x70);
PLACE(CharaPackInfo, side, 0x74);
PLACE(CharaPackInfo, id, 0x78);
PLACE(CharaPackInfo, secondaryId, 0x7C);
PLACE(CharaPackInfo, linkId, 0x80);
PLACE(CharaPackInfo, paramIndex, 0x84);
PLACE(CharaPackInfo, costume, 0x88);
PLACE(CharaPackInfo, variant, 0x8C);
PLACE(CharaPackInfo, level, 0x90);
PLACE(CharaPackInfo, spawn, 0x94);
PLACE(CharaPackInfo, f98, 0x98);
PLACE(CharaPackInfo, battleEnemyId, 0x9C);
PLACE(CharaPackInfo, scriptMarker, 0xA0);
PLACE(CharaPackInfo, params, 0xA4);
PLACE(CharaPackInfo, player, 0xA8);
PLACE(CharaPackInfo, quiet, 0xA9);
PLACE(CharaPackInfo, force, 0xAA);
PLACE(CharaPackInfo, ready, 0xAB);
PLACE(CharaPackInfo, positionDirty, 0xAC);
PLACE(CharaPackInfo, rotationDirty, 0xAD);
PLACE(CharaPackInfo, immediate, 0xAE);
PLACE(CharaPackInfo, fAF, 0xAF);
PLACE(CharaPackInfo, altData, 0xB0);
PLACE(CharaPackInfo, async, 0xB1);
PLACE(CharaPackInfo, padB2, 0xB2);
SIZE(CharaPackVector, 0x10);
PLACE(CharaPackVector, x, 0x0);
PLACE(CharaPackVector, y, 0x4);
PLACE(CharaPackVector, z, 0x8);
PLACE(CharaPackVector, w, 0xC);
SIZE(CharaRotation, 0x18);
PLACE(CharaRotation, id, 0x0);
PLACE(CharaRotation, x, 0x4);
PLACE(CharaRotation, y, 0x8);
PLACE(CharaRotation, z, 0xC);
PLACE(CharaRotation, speed, 0x10);
PLACE(CharaRotation, angle, 0x14);
SIZE(CharaRotationList, 0x10);
PLACE(CharaRotationList, vtable, 0x0);
PLACE(CharaRotationList, entries, 0x4);
PLACE(CharaRotationList, count, 0x8);
PLACE(CharaRotationList, active, 0xC);
SIZE(CharaViewer, 0x80);
PLACE(CharaViewer, pad0, 0x0);
PLACE(CharaViewer, vtable, 0x44);
PLACE(CharaViewer, pad48, 0x48);
PLACE(CharaViewer, scaleX, 0x50);
PLACE(CharaViewer, scaleY, 0x54);
PLACE(CharaViewer, scaleZ, 0x58);
PLACE(CharaViewer, scaleW, 0x5C);
PLACE(CharaViewer, x, 0x60);
PLACE(CharaViewer, y, 0x64);
PLACE(CharaViewer, z, 0x68);
PLACE(CharaViewer, w, 0x6C);
PLACE(CharaViewer, angle, 0x70);
PLACE(CharaViewer, active, 0x74);
PLACE(CharaViewer, pad75, 0x75);
SIZE(CharacterAssets, 0x20C);
PLACE(CharacterAssets, playerPack, 0x0);
PLACE(CharacterAssets, playerTexture, 0x80);
PLACE(CharacterAssets, partnerPack, 0x100);
PLACE(CharacterAssets, partnerTexture, 0x180);
PLACE(CharacterAssets, playerId, 0x200);
PLACE(CharacterAssets, partnerId, 0x204);
PLACE(CharacterAssets, state, 0x208);
SIZE(CharacterData, 0x290);
PLACE(CharacterData, id, 0x0);
PLACE(CharacterData, group, 0x4);
PLACE(CharacterData, flags, 0x8);
PLACE(CharacterData, variant, 0xC);
PLACE(CharacterData, costume, 0x10);
PLACE(CharacterData, file, 0x14);
PLACE(CharacterData, f18, 0x18);
PLACE(CharacterData, effectPack, 0x1C);
PLACE(CharacterData, resource, 0x20);
PLACE(CharacterData, motionPaks, 0x250);
PLACE(CharacterData, uvAnimPak, 0x270);
PLACE(CharacterData, texBank, 0x274);
PLACE(CharacterData, node, 0x278);
PLACE(CharacterData, pad284, 0x284);
SIZE(Choice, 0x290);
PLACE(Choice, pad0, 0x0);
PLACE(Choice, done, 0x34);
PLACE(Choice, pad35, 0x35);
PLACE(Choice, vtable, 0x44);
PLACE(Choice, mob, 0x48);
PLACE(Choice, pad4C, 0x4C);
PLACE(Choice, surface, 0x50);
PLACE(Choice, step, 0xB0);
PLACE(Choice, flags, 0xB4);
PLACE(Choice, row, 0xB8);
PLACE(Choice, rowCount, 0xBC);
PLACE(Choice, text, 0xC0);
PLACE(Choice, disabled, 0x280);
PLACE(Choice, pad287, 0x287);
SIZE(Collision, 0x60);
PLACE(Collision, data, 0x0);
PLACE(Collision, flags, 0x4);
PLACE(Collision, pad8, 0x8);
PLACE(Collision, useGrid, 0xC);
PLACE(Collision, matrix, 0x10);
PLACE(Collision, node, 0x50);
PLACE(Collision, pad5C, 0x5C);
SIZE(CollisionCell, 0x8);
PLACE(CollisionCell, count, 0x0);
PLACE(CollisionCell, tris, 0x4);
SIZE(CollisionGroup, 0x5C);
PLACE(CollisionGroup, pad0, 0x0);
PLACE(CollisionGroup, list, 0x50);
SIZE(CollisionGroupEntry, 0xC);
PLACE(CollisionGroupEntry, f0, 0x0);
PLACE(CollisionGroupEntry, count, 0x4);
PLACE(CollisionGroupEntry, attrs, 0x8);
SIZE(CollisionMesh, 0x30);
PLACE(CollisionMesh, groupCount, 0x0);
PLACE(CollisionMesh, cellCount, 0x4);
PLACE(CollisionMesh, triCount, 0x8);
PLACE(CollisionMesh, vertexCount, 0xC);
PLACE(CollisionMesh, groups, 0x10);
PLACE(CollisionMesh, cells, 0x14);
PLACE(CollisionMesh, triangles, 0x18);
PLACE(CollisionMesh, vertices, 0x1C);
PLACE(CollisionMesh, normals, 0x20);
PLACE(CollisionMesh, width, 0x24);
PLACE(CollisionMesh, depth, 0x26);
PLACE(CollisionMesh, originX, 0x28);
PLACE(CollisionMesh, originZ, 0x2C);
SIZE(CollisionTriangle, 0x14);
PLACE(CollisionTriangle, attributes, 0xC);
PLACE(CollisionTriangle, group, 0x10);
SIZE(Color, 0x4);
PLACE(Color, r, 0x0);
PLACE(Color, g, 0x1);
PLACE(Color, b, 0x2);
PLACE(Color, a, 0x3);
SIZE(ColorAnim, 0x4);
PLACE(ColorAnim, data, 0x0);
SIZE(ColorAnimData, 0x10);
PLACE(ColorAnimData, f0, 0x0);
PLACE(ColorAnimData, rate, 0x4);
PLACE(ColorAnimData, trackCount, 0x8);
PLACE(ColorAnimData, tracks, 0xC);
SIZE(ColorAnimKey, 0x14);
PLACE(ColorAnimKey, frame, 0x0);
PLACE(ColorAnimKey, r, 0x4);
PLACE(ColorAnimKey, g, 0x8);
PLACE(ColorAnimKey, b, 0xC);
PLACE(ColorAnimKey, a, 0x10);
SIZE(ColorAnimTrack, 0x30);
PLACE(ColorAnimTrack, pad00, 0x0);
PLACE(ColorAnimTrack, id, 0x20);
PLACE(ColorAnimTrack, keyCount, 0x24);
PLACE(ColorAnimTrack, hasColor, 0x28);
PLACE(ColorAnimTrack, hasAlpha, 0x29);
PLACE(ColorAnimTrack, pad2A, 0x2A);
PLACE(ColorAnimTrack, keys, 0x2C);
SIZE(ColorKey, 0x10);
PLACE(ColorKey, frame, 0x0);
PLACE(ColorKey, jump, 0x2);
PLACE(ColorKey, curve, 0x3);
PLACE(ColorKey, tag, 0x4);
PLACE(ColorKey, r, 0x8);
PLACE(ColorKey, g, 0xA);
PLACE(ColorKey, b, 0xC);
PLACE(ColorKey, a, 0xE);
SIZE(ColorKeyAnim, 0x24);
PLACE(ColorKeyAnim, time, 0x0);
PLACE(ColorKeyAnim, flags, 0x4);
PLACE(ColorKeyAnim, key, 0x5);
PLACE(ColorKeyAnim, pad6, 0x6);
PLACE(ColorKeyAnim, r, 0x10);
PLACE(ColorKeyAnim, g, 0x14);
PLACE(ColorKeyAnim, b, 0x18);
PLACE(ColorKeyAnim, a, 0x1C);
PLACE(ColorKeyAnim, red, 0x20);
PLACE(ColorKeyAnim, green, 0x21);
PLACE(ColorKeyAnim, blue, 0x22);
PLACE(ColorKeyAnim, alpha, 0x23);
SIZE(ColorPair, 0x8);
PLACE(ColorPair, from, 0x0);
PLACE(ColorPair, to, 0x4);
SIZE(ColorValue, 0x4);
PLACE(ColorValue, word, 0x0);
PLACE(ColorValue, c, 0x0);
SIZE(ColorVertex, 0x10);
PLACE(ColorVertex, color, 0x0);
PLACE(ColorVertex, x, 0x4);
PLACE(ColorVertex, y, 0x8);
PLACE(ColorVertex, z, 0xC);
SIZE(Contributions, 0x14);
PLACE(Contributions, count, 0x0);
PLACE(Contributions, values, 0x4);
PLACE(Contributions, sources, 0xC);
SIZE(CostumePalettes, 0xC0);
PLACE(CostumePalettes, palettes, 0x0);
SIZE(CostumeTexture, 0x18);
PLACE(CostumeTexture, words, 0x0);
SIZE(CostumeTextures, 0x168);
PLACE(CostumeTextures, ankle, 0x0);
PLACE(CostumeTextures, part1, 0x78);
PLACE(CostumeTextures, part2, 0xF0);
SIZE(DListNode, 0xC);
PLACE(DListNode, data, 0x0);
PLACE(DListNode, next, 0x4);
PLACE(DListNode, prev, 0x8);
SIZE(DayEnd, 0xD0);
PLACE(DayEnd, pad0, 0x0);
PLACE(DayEnd, phase, 0x10);
PLACE(DayEnd, pad14, 0x14);
PLACE(DayEnd, done, 0x34);
PLACE(DayEnd, pad35, 0x35);
PLACE(DayEnd, vtable, 0x44);
PLACE(DayEnd, pad48, 0x48);
PLACE(DayEnd, layout, 0x50);
PLACE(DayEnd, state, 0xB0);
PLACE(DayEnd, step, 0xC0);
PLACE(DayEnd, padC4, 0xC4);
PLACE(DayEnd, seHandle, 0xC8);
PLACE(DayEnd, finished, 0xCC);
PLACE(DayEnd, padCD, 0xCD);
SIZE(DayResult, 0xC0);
PLACE(DayResult, pad0, 0x0);
PLACE(DayResult, vtable, 0x44);
PLACE(DayResult, mob, 0x48);
PLACE(DayResult, pad4C, 0x4C);
PLACE(DayResult, surface, 0x50);
PLACE(DayResult, animFlags, 0xA0);
PLACE(DayResult, activeState, 0xA4);
PLACE(DayResult, nextState, 0xA8);
PLACE(DayResult, state, 0xAC);
PLACE(DayResult, step, 0xB0);
PLACE(DayResult, fB4, 0xB4);
PLACE(DayResult, file, 0xB8);
PLACE(DayResult, padBC, 0xBC);
SIZE(DeadEnd, 0xD0);
PLACE(DeadEnd, pad0, 0x0);
PLACE(DeadEnd, done, 0x34);
PLACE(DeadEnd, pad35, 0x35);
PLACE(DeadEnd, vtable, 0x44);
PLACE(DeadEnd, pad48, 0x48);
PLACE(DeadEnd, image, 0x50);
PLACE(DeadEnd, state, 0xA0);
PLACE(DeadEnd, params, 0xB4);
PLACE(DeadEnd, padB6, 0xB6);
PLACE(DeadEnd, alpha, 0xB8);
PLACE(DeadEnd, fadeFrames, 0xBC);
PLACE(DeadEnd, kind, 0xC0);
PLACE(DeadEnd, padC4, 0xC4);
SIZE(DeadEndParams, 0x2);
PLACE(DeadEndParams, busy, 0x0);
PLACE(DeadEndParams, finished, 0x1);
SIZE(DemoScene, 0x50);
PLACE(DemoScene, pad0, 0x0);
PLACE(DemoScene, done, 0x34);
PLACE(DemoScene, pad35, 0x35);
PLACE(DemoScene, vtable, 0x44);
PLACE(DemoScene, step, 0x48);
PLACE(DemoScene, pad4C, 0x4C);
SIZE(DesignData, 0x20);
PLACE(DesignData, f0, 0x0);
PLACE(DesignData, modelCount, 0x4);
PLACE(DesignData, partCount, 0x8);
PLACE(DesignData, markerCount, 0xC);
PLACE(DesignData, models, 0x10);
PLACE(DesignData, parts, 0x14);
PLACE(DesignData, markers, 0x18);
PLACE(DesignData, f1C, 0x1C);
SIZE(DesignMarker, 0x60);
PLACE(DesignMarker, position, 0x0);
PLACE(DesignMarker, rotation, 0x10);
PLACE(DesignMarker, f20, 0x20);
PLACE(DesignMarker, height, 0x24);
PLACE(DesignMarker, id, 0x28);
PLACE(DesignMarker, flags, 0x2C);
PLACE(DesignMarker, pad30, 0x30);
PLACE(DesignMarker, script, 0x50);
PLACE(DesignMarker, pad54, 0x54);
SIZE(DesignModel, 0x20);
PLACE(DesignModel, w, 0x0);
PLACE(DesignModel, instances, 0x1C);
PLACE(DesignModel, flags, 0x1E);
SIZE(DesignPart, 0x30);
PLACE(DesignPart, pos, 0x0);
PLACE(DesignPart, f10, 0x10);
PLACE(DesignPart, yaw, 0x14);
PLACE(DesignPart, f18, 0x18);
PLACE(DesignPart, f1C, 0x1C);
PLACE(DesignPart, modelIndex, 0x20);
PLACE(DesignPart, flags, 0x24);
PLACE(DesignPart, pad28, 0x28);
SIZE(DirKeyAnim, 0x1C);
PLACE(DirKeyAnim, time, 0x0);
PLACE(DirKeyAnim, flags, 0x4);
PLACE(DirKeyAnim, key, 0x5);
PLACE(DirKeyAnim, pad6, 0x6);
PLACE(DirKeyAnim, direction, 0x8);
PLACE(DirKeyAnim, spreadAngle, 0x14);
PLACE(DirKeyAnim, spreadRandom, 0x18);
SIZE(DrawRange, 0xC);
PLACE(DrawRange, strip, 0x0);
PLACE(DrawRange, pad1, 0x1);
PLACE(DrawRange, count, 0x4);
PLACE(DrawRange, vertices, 0x8);
SIZE(DungeonDamage, 0x140);
PLACE(DungeonDamage, pad0, 0x0);
PLACE(DungeonDamage, vtable, 0x44);
PLACE(DungeonDamage, pad48, 0x48);
PLACE(DungeonDamage, slots, 0x50);
SIZE(DungeonDamageSlot, 0x30);
PLACE(DungeonDamageSlot, mob, 0x0);
PLACE(DungeonDamageSlot, flags, 0x4);
PLACE(DungeonDamageSlot, amount, 0x8);
PLACE(DungeonDamageSlot, color, 0xC);
PLACE(DungeonDamageSlot, delay, 0x10);
PLACE(DungeonDamageSlot, pad14, 0x14);
PLACE(DungeonDamageSlot, x, 0x20);
PLACE(DungeonDamageSlot, y, 0x24);
PLACE(DungeonDamageSlot, pad28, 0x28);
SIZE(DungeonFloor, 0x90);
PLACE(DungeonFloor, name, 0x0);
PLACE(DungeonFloor, chapter, 0x60);
PLACE(DungeonFloor, area, 0x64);
PLACE(DungeonFloor, clearedArea, 0x68);
PLACE(DungeonFloor, altArea, 0x6C);
PLACE(DungeonFloor, altClearedArea, 0x70);
PLACE(DungeonFloor, entry, 0x74);
PLACE(DungeonFloor, clearedEntry, 0x78);
PLACE(DungeonFloor, openFlag, 0x7C);
PLACE(DungeonFloor, clearFlag, 0x80);
PLACE(DungeonFloor, seenFlag, 0x84);
PLACE(DungeonFloor, fanCount, 0x88);
PLACE(DungeonFloor, altFlag, 0x8C);
SIZE(DungeonHud, 0x2740);
PLACE(DungeonHud, pad0, 0x0);
PLACE(DungeonHud, vtable, 0x44);
PLACE(DungeonHud, statusMob, 0x48);
PLACE(DungeonHud, logMob, 0x4C);
PLACE(DungeonHud, f50, 0x50);
PLACE(DungeonHud, pad54, 0x54);
PLACE(DungeonHud, items, 0x60);
PLACE(DungeonHud, minimapFlags, 0x150);
PLACE(DungeonHud, pad154, 0x154);
PLACE(DungeonHud, flags, 0x15C);
PLACE(DungeonHud, pad160, 0x160);
PLACE(DungeonHud, text, 0x164);
PLACE(DungeonHud, logText, 0x170);
PLACE(DungeonHud, logSpeakers, 0x1190);
PLACE(DungeonHud, logFaces, 0x1210);
PLACE(DungeonHud, logTimes, 0x1290);
PLACE(DungeonHud, logVoices, 0x1310);
PLACE(DungeonHud, logWrite, 0x1390);
PLACE(DungeonHud, logLineTime, 0x1394);
PLACE(DungeonHud, logCount, 0x1398);
PLACE(DungeonHud, lineTime, 0x139C);
PLACE(DungeonHud, lineTimer, 0x13A0);
PLACE(DungeonHud, lineVisible, 0x13A4);
PLACE(DungeonHud, lineSpeaker, 0x13A8);
PLACE(DungeonHud, lineFace, 0x13AC);
PLACE(DungeonHud, lineIndex, 0x13B0);
PLACE(DungeonHud, lineCount, 0x13B4);
PLACE(DungeonHud, lineVoice, 0x13B8);
PLACE(DungeonHud, lines, 0x13BC);
PLACE(DungeonHud, pad14BE, 0x14BE);
PLACE(DungeonHud, messagePopup, 0x14C0);
PLACE(DungeonHud, shownMessageId, 0x15D8);
PLACE(DungeonHud, pad15DC, 0x15DC);
PLACE(DungeonHud, message, 0x15F0);
PLACE(DungeonHud, messageIds, 0x2610);
PLACE(DungeonHud, currentMessageId, 0x2690);
PLACE(DungeonHud, messageWrite, 0x2694);
PLACE(DungeonHud, messageTimer, 0x2698);
PLACE(DungeonHud, messageCount, 0x269C);
PLACE(DungeonHud, messageTime, 0x26A0);
PLACE(DungeonHud, state, 0x26A4);
PLACE(DungeonHud, f26A8, 0x26A8);
PLACE(DungeonHud, messageSide, 0x26AC);
PLACE(DungeonHud, currentMessage, 0x26B0);
PLACE(DungeonHud, pad2731, 0x2731);
PLACE(DungeonHud, visible, 0x2738);
PLACE(DungeonHud, pad2739, 0x2739);
SIZE(DungeonIcon, 0x14);
PLACE(DungeonIcon, kind, 0x0);
PLACE(DungeonIcon, id, 0x4);
PLACE(DungeonIcon, filename, 0x8);
PLACE(DungeonIcon, name, 0xC);
PLACE(DungeonIcon, flags, 0x10);
SIZE(DungeonMap, 0x24);
PLACE(DungeonMap, models, 0x0);
PLACE(DungeonMap, grid, 0x4);
PLACE(DungeonMap, design, 0x8);
PLACE(DungeonMap, flags, 0xC);
PLACE(DungeonMap, tiles, 0x10);
PLACE(DungeonMap, entries, 0x14);
PLACE(DungeonMap, pad18, 0x18);
PLACE(DungeonMap, cells, 0x20);
SIZE(DungeonMapGrid, 0x30);
PLACE(DungeonMapGrid, f0, 0x0);
PLACE(DungeonMapGrid, pad4, 0x4);
PLACE(DungeonMapGrid, width, 0x24);
PLACE(DungeonMapGrid, height, 0x26);
PLACE(DungeonMapGrid, originX, 0x28);
PLACE(DungeonMapGrid, originZ, 0x2C);
SIZE(DungeonMenu, 0x1A0);
PLACE(DungeonMenu, pad0, 0x0);
PLACE(DungeonMenu, vtable, 0x44);
PLACE(DungeonMenu, mob, 0x48);
PLACE(DungeonMenu, pad4C, 0x4C);
PLACE(DungeonMenu, indicator, 0x50);
PLACE(DungeonMenu, scrollFlags, 0xB0);
PLACE(DungeonMenu, step, 0xB4);
PLACE(DungeonMenu, listStep, 0xB8);
PLACE(DungeonMenu, tab, 0xBC);
PLACE(DungeonMenu, helpMode, 0xC0);
PLACE(DungeonMenu, tabCursor, 0xC4);
PLACE(DungeonMenu, itemCount, 0xC8);
PLACE(DungeonMenu, visibleItems, 0xCC);
PLACE(DungeonMenu, itemRow, 0xD0);
PLACE(DungeonMenu, itemCursor, 0xD4);
PLACE(DungeonMenu, padD8, 0xD8);
PLACE(DungeonMenu, skillCount, 0xE8);
PLACE(DungeonMenu, visibleSkills, 0xEC);
PLACE(DungeonMenu, skillRow, 0xF0);
PLACE(DungeonMenu, skillCursor, 0xF4);
PLACE(DungeonMenu, padF8, 0xF8);
PLACE(DungeonMenu, scrollBar, 0x100);
PLACE(DungeonMenu, area, 0x190);
PLACE(DungeonMenu, f194, 0x194);
PLACE(DungeonMenu, pad198, 0x198);
SIZE(DungeonNext, 0xD0);
PLACE(DungeonNext, pad0, 0x0);
PLACE(DungeonNext, done, 0x34);
PLACE(DungeonNext, pad35, 0x35);
PLACE(DungeonNext, vtable, 0x44);
PLACE(DungeonNext, pad48, 0x48);
PLACE(DungeonNext, layout, 0x50);
PLACE(DungeonNext, textData, 0xB0);
PLACE(DungeonNext, textSize, 0xB4);
PLACE(DungeonNext, text, 0xB8);
PLACE(DungeonNext, visible, 0xC4);
PLACE(DungeonNext, padC5, 0xC5);
SIZE(DungeonPartEntry, 0x1C);
PLACE(DungeonPartEntry, state, 0x0);
PLACE(DungeonPartEntry, on, 0x4);
PLACE(DungeonPartEntry, instant, 0x5);
PLACE(DungeonPartEntry, pad6, 0x6);
PLACE(DungeonPartEntry, alpha, 0x8);
PLACE(DungeonPartEntry, padC, 0xC);
PLACE(DungeonPartEntry, part, 0x18);
SIZE(DungeonSelect, 0x320);
PLACE(DungeonSelect, pad0, 0x0);
PLACE(DungeonSelect, phase, 0x10);
PLACE(DungeonSelect, pad14, 0x14);
PLACE(DungeonSelect, done, 0x34);
PLACE(DungeonSelect, pad35, 0x35);
PLACE(DungeonSelect, vtable, 0x44);
PLACE(DungeonSelect, pad48, 0x48);
PLACE(DungeonSelect, background, 0x50);
PLACE(DungeonSelect, main, 0xB0);
PLACE(DungeonSelect, state, 0x110);
PLACE(DungeonSelect, step, 0x120);
PLACE(DungeonSelect, cursor, 0x124);
PLACE(DungeonSelect, choice, 0x128);
PLACE(DungeonSelect, finished, 0x12C);
PLACE(DungeonSelect, pad12D, 0x12D);
PLACE(DungeonSelect, popup, 0x130);
PLACE(DungeonSelect, dialog, 0x190);
PLACE(DungeonSelect, dialogState, 0x290);
PLACE(DungeonSelect, pad294, 0x294);
PLACE(DungeonSelect, fade, 0x2C0);
PLACE(DungeonSelect, scrollX, 0x2F0);
PLACE(DungeonSelect, scrollY, 0x2F4);
PLACE(DungeonSelect, pad2F8, 0x2F8);
PLACE(DungeonSelect, data, 0x300);
PLACE(DungeonSelect, entries, 0x304);
PLACE(DungeonSelect, entryCount, 0x308);
PLACE(DungeonSelect, requestArea, 0x30C);
PLACE(DungeonSelect, requestEntry, 0x310);
PLACE(DungeonSelect, chapter, 0x314);
PLACE(DungeonSelect, pad318, 0x318);
SIZE(Effect, 0x170);
PLACE(Effect, data, 0x0);
PLACE(Effect, list, 0x4);
PLACE(Effect, pack, 0x8);
PLACE(Effect, time, 0xC);
PLACE(Effect, world, 0x10);
PLACE(Effect, local, 0x50);
PLACE(Effect, flags, 0x90);
PLACE(Effect, trackIds, 0x92);
PLACE(Effect, trackCount, 0xD2);
PLACE(Effect, padD3, 0xD3);
PLACE(Effect, tag, 0xD4);
PLACE(Effect, lights, 0xD8);
PLACE(Effect, updateCallback, 0xDC);
PLACE(Effect, drawCallback, 0xE0);
PLACE(Effect, updateArg, 0xE4);
PLACE(Effect, drawArg, 0xE8);
PLACE(Effect, bone, 0xEC);
PLACE(Effect, target, 0xF0);
PLACE(Effect, boneFlags, 0xF4);
PLACE(Effect, callbackFlags, 0xF6);
PLACE(Effect, skeleton, 0xF8);
PLACE(Effect, fFC, 0xFC);
PLACE(Effect, f100, 0x100);
PLACE(Effect, timeScale, 0x104);
PLACE(Effect, position, 0x108);
PLACE(Effect, rotation, 0x114);
PLACE(Effect, scale, 0x120);
PLACE(Effect, pad12C, 0x12C);
PLACE(Effect, color, 0x130);
PLACE(Effect, f140, 0x140);
PLACE(Effect, pad141, 0x141);
PLACE(Effect, key, 0x160);
PLACE(Effect, key2, 0x164);
PLACE(Effect, pad168, 0x168);
SIZE(EffectGroup, 0xC);
PLACE(EffectGroup, flags, 0x0);
SIZE(EffectHeapBlock, 0x10);
PLACE(EffectHeapBlock, next, 0x0);
PLACE(EffectHeapBlock, size, 0x4);
PLACE(EffectHeapBlock, magic, 0x8);
PLACE(EffectHeapBlock, padC, 0xC);
SIZE(EffectLight, 0x1C);
PLACE(EffectLight, position, 0x0);
PLACE(EffectLight, color, 0xC);
PLACE(EffectLight, radiusSquared, 0x18);
SIZE(EffectLightList, 0xF0);
PLACE(EffectLightList, position, 0x0);
PLACE(EffectLightList, lights, 0xC);
PLACE(EffectLightList, count, 0xEC);
PLACE(EffectLightList, padED, 0xED);
SIZE(EffectList, 0xC);
PLACE(EffectList, effects, 0x0);
PLACE(EffectList, count, 0x4);
PLACE(EffectList, used, 0x8);
SIZE(EffectModel, 0x14);
PLACE(EffectModel, visible, 0x0);
PLACE(EffectModel, pad1, 0x1);
PLACE(EffectModel, model, 0x4);
PLACE(EffectModel, motion, 0x8);
PLACE(EffectModel, uvAnim, 0xC);
PLACE(EffectModel, isClone, 0x10);
PLACE(EffectModel, pad11, 0x11);
SIZE(EffectModelData, 0x290);
PLACE(EffectModelData, model, 0x0);
PLACE(EffectModelData, v230, 0x230);
PLACE(EffectModelData, rotation, 0x240);
PLACE(EffectModelData, scale, 0x280);
PLACE(EffectModelData, size, 0x28C);
SIZE(EffectPack, 0x24);
PLACE(EffectPack, id, 0x0);
PLACE(EffectPack, name, 0x4);
PLACE(EffectPack, effects, 0x8);
PLACE(EffectPack, textures, 0xC);
PLACE(EffectPack, models, 0x10);
PLACE(EffectPack, f14, 0x14);
PLACE(EffectPack, flags, 0x18);
PLACE(EffectPack, refCount, 0x1C);
PLACE(EffectPack, effectCount, 0x1E);
PLACE(EffectPack, textureCount, 0x1F);
PLACE(EffectPack, modelCount, 0x20);
PLACE(EffectPack, pad21, 0x21);
SIZE(EffectPackChunk, 0x24);
PLACE(EffectPackChunk, size, 0x0);
PLACE(EffectPackChunk, type, 0x4);
PLACE(EffectPackChunk, pad05, 0x5);
PLACE(EffectPackChunk, name, 0x8);
PLACE(EffectPackChunk, data, 0x20);
SIZE(EffectPackEntry, 0x8);
PLACE(EffectPackEntry, name, 0x0);
PLACE(EffectPackEntry, data, 0x4);
SIZE(EffectPackHeader, 0x10);
PLACE(EffectPackHeader, magic, 0x0);
PLACE(EffectPackHeader, version, 0x4);
PLACE(EffectPackHeader, pad06, 0x6);
PLACE(EffectPackHeader, effectCount, 0xC);
PLACE(EffectPackHeader, modelCount, 0xD);
PLACE(EffectPackHeader, pad0E, 0xE);
PLACE(EffectPackHeader, textureCount, 0xF);
SIZE(EffectPackPool, 0xC);
PLACE(EffectPackPool, items, 0x0);
PLACE(EffectPackPool, capacity, 0x4);
PLACE(EffectPackPool, count, 0x8);
SIZE(EffectParam, 0x20);
PLACE(EffectParam, mask, 0x0);
PLACE(EffectParam, type, 0x4);
PLACE(EffectParam, delay, 0x8);
PLACE(EffectParam, feedback, 0xC);
PLACE(EffectParam, volLeft, 0x10);
PLACE(EffectParam, volRight, 0x14);
PLACE(EffectParam, dry, 0x18);
PLACE(EffectParam, wet, 0x1C);
SIZE(EffectRenderContext, 0x2C);
PLACE(EffectRenderContext, emitter, 0x0);
PLACE(EffectRenderContext, pack, 0x4);
PLACE(EffectRenderContext, mode, 0x8);
PLACE(EffectRenderContext, kind, 0xC);
PLACE(EffectRenderContext, space, 0x10);
PLACE(EffectRenderContext, follow, 0x14);
PLACE(EffectRenderContext, pad15, 0x15);
PLACE(EffectRenderContext, noScale, 0x18);
PLACE(EffectRenderContext, ofsScale, 0x1C);
PLACE(EffectRenderContext, onScreen, 0x20);
PLACE(EffectRenderContext, needsMatrix, 0x24);
PLACE(EffectRenderContext, color, 0x28);
SIZE(EffectSlot, 0x10);
PLACE(EffectSlot, isEventEffect, 0x0);
PLACE(EffectSlot, effect, 0x4);
PLACE(EffectSlot, time, 0x8);
PLACE(EffectSlot, f0C, 0xC);
SIZE(EffectTexture, 0x30);
PLACE(EffectTexture, data, 0x0);
PLACE(EffectTexture, id, 0x4);
PLACE(EffectTexture, pad5, 0x5);
PLACE(EffectTexture, f8, 0x8);
PLACE(EffectTexture, width, 0xC);
PLACE(EffectTexture, height, 0x10);
PLACE(EffectTexture, halfWidth, 0x14);
PLACE(EffectTexture, halfHeight, 0x18);
PLACE(EffectTexture, pad1C, 0x1C);
SIZE(EffectTrack, 0x4C);
PLACE(EffectTrack, data, 0x0);
PLACE(EffectTrack, flags, 0x4);
PLACE(EffectTrack, startFrame, 0x6);
PLACE(EffectTrack, emitterIds, 0x8);
PLACE(EffectTrack, id, 0x48);
PLACE(EffectTrack, liveCount, 0x4A);
PLACE(EffectTrack, emitterCount, 0x4B);
SIZE(EffectTrackEntry, 0x6);
PLACE(EffectTrackEntry, id, 0x0);
PLACE(EffectTrackEntry, f2, 0x2);
PLACE(EffectTrackEntry, hasLight, 0x4);
SIZE(EffectTrackPool, 0x10);
PLACE(EffectTrackPool, items, 0x0);
PLACE(EffectTrackPool, capacity, 0x4);
PLACE(EffectTrackPool, count, 0x8);
PLACE(EffectTrackPool, last, 0xC);
SIZE(EffectView, 0x1E0);
PLACE(EffectView, view, 0x0);
PLACE(EffectView, rotation, 0x40);
PLACE(EffectView, rotX, 0x80);
PLACE(EffectView, rotY, 0xC0);
PLACE(EffectView, effect, 0x100);
PLACE(EffectView, pad104, 0x104);
PLACE(EffectView, inverse, 0x110);
PLACE(EffectView, worldView, 0x150);
PLACE(EffectView, distance, 0x190);
PLACE(EffectView, depth, 0x194);
PLACE(EffectView, corners, 0x198);
PLACE(EffectView, counterA, 0x1C8);
PLACE(EffectView, counterB, 0x1CC);
PLACE(EffectView, counterC, 0x1D0);
PLACE(EffectView, pad1D4, 0x1D4);
SIZE(EffectWork, 0x3A0);
PLACE(EffectWork, buffer, 0x0);
PLACE(EffectWork, pos, 0x4);
PLACE(EffectWork, pad10, 0x10);
PLACE(EffectWork, count, 0x40);
PLACE(EffectWork, pad41, 0x41);
PLACE(EffectWork, quads, 0x44);
PLACE(EffectWork, colors, 0x364);
PLACE(EffectWork, rotation, 0x38C);
PLACE(EffectWork, screenX, 0x390);
PLACE(EffectWork, screenY, 0x394);
PLACE(EffectWork, pad398, 0x398);
PLACE(EffectWork, flags, 0x39C);
PLACE(EffectWork, pad39D, 0x39D);
SIZE(Effects, 0x54);
PLACE(Effects, groups, 0x0);
SIZE(Emitter, 0xFC);
PLACE(Emitter, depthFade, 0x0);
PLACE(Emitter, positionKeys, 0x4);
PLACE(Emitter, shapeKeys, 0x8);
PLACE(Emitter, directionKeys, 0xC);
PLACE(Emitter, rateKeys, 0x10);
PLACE(Emitter, textureKeys, 0x14);
PLACE(Emitter, uvKeys, 0x18);
PLACE(Emitter, uvKeys2, 0x1C);
PLACE(Emitter, scaleKeys, 0x20);
PLACE(Emitter, speedKeys, 0x24);
PLACE(Emitter, colorKeys, 0x28);
PLACE(Emitter, rotationKeys, 0x2C);
PLACE(Emitter, forceKeys, 0x30);
PLACE(Emitter, offsetKeys, 0x34);
PLACE(Emitter, lastPosition, 0x38);
PLACE(Emitter, position, 0x44);
PLACE(Emitter, shape, 0x58);
PLACE(Emitter, direction, 0x78);
PLACE(Emitter, rate, 0x94);
PLACE(Emitter, gravity, 0xA4);
PLACE(Emitter, kind, 0xA8);
PLACE(Emitter, rotationOrder, 0xAC);
PLACE(Emitter, fadeInStart, 0xB0);
PLACE(Emitter, fadeInRate, 0xB4);
PLACE(Emitter, fadeOutEnd, 0xB8);
PLACE(Emitter, fadeOutRate, 0xBC);
PLACE(Emitter, fC0, 0xC0);
PLACE(Emitter, startTime, 0xC4);
PLACE(Emitter, endTime, 0xC8);
PLACE(Emitter, time, 0xCC);
PLACE(Emitter, lastSpawnTime, 0xD0);
PLACE(Emitter, particleLife, 0xD6);
PLACE(Emitter, id, 0xD8);
PLACE(Emitter, parentEmitter, 0xDA);
PLACE(Emitter, index, 0xDC);
PLACE(Emitter, priority, 0xDD);
PLACE(Emitter, timeScaleRandom, 0xDE);
PLACE(Emitter, padDF, 0xDF);
PLACE(Emitter, particles, 0xE0);
PLACE(Emitter, quads, 0xEC);
PLACE(Emitter, quadCount, 0xF0);
PLACE(Emitter, padF2, 0xF2);
PLACE(Emitter, textureWrap, 0xF4);
PLACE(Emitter, textureWrap2, 0xF8);
SIZE(EmitterEntry, 0xE);
PLACE(EmitterEntry, startTime, 0x0);
PLACE(EmitterEntry, endTime, 0x2);
PLACE(EmitterEntry, dataOffset, 0x4);
PLACE(EmitterEntry, parentIndex, 0x6);
PLACE(EmitterEntry, followMode, 0x7);
PLACE(EmitterEntry, priority, 0x8);
PLACE(EmitterEntry, f9, 0x9);
PLACE(EmitterEntry, depthFadeOffset, 0xA);
PLACE(EmitterEntry, fC, 0xC);
PLACE(EmitterEntry, blendMode, 0xD);
SIZE(EmitterPool, 0x10);
PLACE(EmitterPool, items, 0x0);
PLACE(EmitterPool, capacity, 0x4);
PLACE(EmitterPool, count, 0x8);
PLACE(EmitterPool, last, 0xC);
SIZE(EmptyAction, 0x44);
SIZE(EnemyFlag, 0x8);
PLACE(EnemyFlag, id, 0x0);
PLACE(EnemyFlag, value, 0x4);
PLACE(EnemyFlag, used, 0x5);
PLACE(EnemyFlag, pad6, 0x6);
SIZE(EnemyParam, 0x58);
PLACE(EnemyParam, id, 0x0);
PLACE(EnemyParam, baseId, 0x2);
PLACE(EnemyParam, level, 0x4);
PLACE(EnemyParam, strength, 0x6);
PLACE(EnemyParam, endurance, 0x8);
PLACE(EnemyParam, agility, 0xA);
PLACE(EnemyParam, magic, 0xC);
PLACE(EnemyParam, luck, 0xE);
PLACE(EnemyParam, baseHp, 0x10);
PLACE(EnemyParam, baseMp, 0x12);
PLACE(EnemyParam, ailmentResist, 0x14);
PLACE(EnemyParam, effectResist2, 0x16);
PLACE(EnemyParam, effectResist3, 0x18);
PLACE(EnemyParam, effectResist4, 0x1A);
PLACE(EnemyParam, effectResist5, 0x1C);
PLACE(EnemyParam, exp, 0x1E);
PLACE(EnemyParam, money, 0x20);
PLACE(EnemyParam, dropKind, 0x22);
PLACE(EnemyParam, dropId, 0x24);
PLACE(EnemyParam, pad26, 0x26);
PLACE(EnemyParam, otherDropKind, 0x28);
PLACE(EnemyParam, otherDropId, 0x2A);
PLACE(EnemyParam, pad2C, 0x2C);
PLACE(EnemyParam, rareDropRate, 0x2E);
PLACE(EnemyParam, dropRate, 0x30);
PLACE(EnemyParam, killRanks, 0x32);
PLACE(EnemyParam, resourceIndex, 0x44);
PLACE(EnemyParam, flags, 0x46);
PLACE(EnemyParam, maxHp, 0x48);
PLACE(EnemyParam, maxMp, 0x4C);
PLACE(EnemyParam, hp, 0x50);
PLACE(EnemyParam, mp, 0x54);
SIZE(EquipEntry, 0xBC);
PLACE(EquipEntry, param, 0x0);
PLACE(EquipEntry, count, 0xB8);
SIZE(EquipMenu, 0xB10);
PLACE(EquipMenu, pad0, 0x0);
PLACE(EquipMenu, done, 0x34);
PLACE(EquipMenu, pad35, 0x35);
PLACE(EquipMenu, vtable, 0x44);
PLACE(EquipMenu, pad48, 0x48);
PLACE(EquipMenu, layout, 0x50);
PLACE(EquipMenu, countMarks, 0xB0);
PLACE(EquipMenu, slotIcons, 0x240);
PLACE(EquipMenu, slotEquippedMarks, 0x2E0);
PLACE(EquipMenu, effectIcons, 0x380);
PLACE(EquipMenu, listIcons, 0x420);
PLACE(EquipMenu, listEquippedMarks, 0x600);
PLACE(EquipMenu, skillIcons, 0x7E0);
PLACE(EquipMenu, indicator, 0x880);
PLACE(EquipMenu, cursor, 0x8E0);
PLACE(EquipMenu, state, 0x8EC);
PLACE(EquipMenu, params, 0x900);
PLACE(EquipMenu, text, 0x91C);
PLACE(EquipMenu, pad928, 0x928);
PLACE(EquipMenu, scrollBar, 0x930);
PLACE(EquipMenu, dialog, 0x9C0);
PLACE(EquipMenu, helpTab, 0xAF0);
PLACE(EquipMenu, savedScroll, 0xAF4);
PLACE(EquipMenu, savedRow, 0xAF8);
PLACE(EquipMenu, repeatDelay, 0xAFC);
PLACE(EquipMenu, finished, 0xB00);
PLACE(EquipMenu, padB01, 0xB01);
PLACE(EquipMenu, fB04, 0xB04);
PLACE(EquipMenu, padB08, 0xB08);
SIZE(EquipMenuParams, 0x1C);
PLACE(EquipMenuParams, scroll, 0x0);
PLACE(EquipMenuParams, row, 0x4);
PLACE(EquipMenuParams, startScroll, 0x8);
PLACE(EquipMenuParams, startRow, 0xC);
PLACE(EquipMenuParams, slot, 0x10);
PLACE(EquipMenuParams, f14, 0x14);
PLACE(EquipMenuParams, started, 0x18);
PLACE(EquipMenuParams, initialized, 0x19);
SIZE(EquipParam, 0xB8);
PLACE(EquipParam, category, 0x0);
PLACE(EquipParam, id, 0x4);
PLACE(EquipParam, name, 0x8);
PLACE(EquipParam, skill1, 0x28);
PLACE(EquipParam, skill1Category, 0x2C);
PLACE(EquipParam, skill1Item, 0x30);
PLACE(EquipParam, skill2, 0x34);
PLACE(EquipParam, skill2Category, 0x38);
PLACE(EquipParam, skill2Item, 0x3C);
PLACE(EquipParam, pad40, 0x40);
PLACE(EquipParam, maxMp, 0x44);
PLACE(EquipParam, mpEffect, 0x48);
PLACE(EquipParam, pad4C, 0x4C);
PLACE(EquipParam, price, 0x50);
PLACE(EquipParam, sellPrice, 0x54);
PLACE(EquipParam, help, 0x58);
PLACE(EquipParam, help2, 0x88);
SIZE(EquipSlot, 0x4);
PLACE(EquipSlot, category, 0x0);
PLACE(EquipSlot, id, 0x2);
SIZE(EquipTable, 0x8);
PLACE(EquipTable, count, 0x0);
PLACE(EquipTable, items, 0x4);
SIZE(Event, 0x1C8);
PLACE(Event, state, 0x0);
PLACE(Event, scriptOffset, 0x4);
PLACE(Event, restores, 0x8);
PLACE(Event, restoreCount, 0x80);
PLACE(Event, keepActorsVisible, 0x84);
PLACE(Event, pad85, 0x85);
PLACE(Event, hiddenActors, 0x88);
PLACE(Event, hiddenActorCount, 0xD8);
PLACE(Event, replaceNextPak, 0xDC);
PLACE(Event, padDD, 0xDD);
PLACE(Event, script, 0xE0);
PLACE(Event, res, 0x1C0);
PLACE(Event, skip, 0x1C4);
PLACE(Event, pad1C5, 0x1C5);
SIZE(EventEffectFile, 0xC);
PLACE(EventEffectFile, pak, 0x0);
PLACE(EventEffectFile, data, 0x4);
PLACE(EventEffectFile, id, 0x8);
SIZE(EventFile, 0x88);
PLACE(EventFile, name, 0x0);
PLACE(EventFile, deferred, 0x80);
PLACE(EventFile, pad81, 0x81);
PLACE(EventFile, id, 0x84);
SIZE(EventHandle, 0x8);
PLACE(EventHandle, handle, 0x0);
PLACE(EventHandle, id, 0x4);
SIZE(EventLoadCmd, 0x48);
PLACE(EventLoadCmd, type, 0x0);
PLACE(EventLoadCmd, data, 0x4);
PLACE(EventLoadCmd, charaId, 0x40);
PLACE(EventLoadCmd, variant, 0x44);
SIZE(EventLoadList, 0x58);
PLACE(EventLoadList, count, 0x0);
PLACE(EventLoadList, pad4, 0x4);
PLACE(EventLoadList, cmds, 0x10);
SIZE(EventModel, 0x16C);
PLACE(EventModel, pad0, 0x0);
PLACE(EventModel, done, 0x34);
PLACE(EventModel, pad35, 0x35);
PLACE(EventModel, vtable, 0x44);
PLACE(EventModel, obj, 0x48);
PLACE(EventModel, state, 0x4C);
PLACE(EventModel, texBank, 0x50);
PLACE(EventModel, layoutRes, 0x54);
PLACE(EventModel, resTable, 0x58);
PLACE(EventModel, pad5C, 0x5C);
PLACE(EventModel, motion, 0x68);
PLACE(EventModel, path, 0x6C);
SIZE(EventModelEntry, 0xC);
PLACE(EventModelEntry, f0, 0x0);
PLACE(EventModelEntry, model, 0x4);
PLACE(EventModelEntry, id, 0x8);
SIZE(EventMotion, 0x4C);
PLACE(EventMotion, slot, 0x0);
PLACE(EventMotion, actorId, 0x4);
PLACE(EventMotion, name, 0x8);
PLACE(EventMotion, id, 0x48);
SIZE(EventMotionStart, 0x10);
PLACE(EventMotionStart, actorId, 0x0);
PLACE(EventMotionStart, slot, 0x4);
PLACE(EventMotionStart, motionId, 0x8);
PLACE(EventMotionStart, loop, 0xC);
SIZE(EventPakName, 0x84);
PLACE(EventPakName, name, 0x0);
PLACE(EventPakName, id, 0x80);
SIZE(EventPicture, 0x70);
PLACE(EventPicture, bank, 0x0);
PLACE(EventPicture, pad4, 0x4);
PLACE(EventPicture, surface, 0x10);
PLACE(EventPicture, id, 0x60);
PLACE(EventPicture, negatePriority, 0x64);
PLACE(EventPicture, pad65, 0x65);
SIZE(EventRes, 0x2D00);
PLACE(EventRes, files, 0x0);
PLACE(EventRes, files2, 0x7F8);
PLACE(EventRes, files3, 0xFF0);
PLACE(EventRes, pakNames, 0x17E8);
PLACE(EventRes, paks, 0x1FA4);
PLACE(EventRes, soundBanks, 0x201C);
PLACE(EventRes, textures, 0x20BC);
PLACE(EventRes, pad2134, 0x2134);
PLACE(EventRes, pictures, 0x2140);
PLACE(EventRes, effectFiles, 0x25A0);
PLACE(EventRes, models, 0x2654);
PLACE(EventRes, motions, 0x26CC);
PLACE(EventRes, camBanks, 0x2B40);
PLACE(EventRes, actors, 0x2B90);
PLACE(EventRes, motionStarts, 0x2BE0);
PLACE(EventRes, pakCount, 0x2CD0);
PLACE(EventRes, soundBankCount, 0x2CD4);
PLACE(EventRes, textureCount, 0x2CD8);
PLACE(EventRes, pictureCount, 0x2CDC);
PLACE(EventRes, effectFileCount, 0x2CE0);
PLACE(EventRes, modelCount, 0x2CE4);
PLACE(EventRes, motionCount, 0x2CE8);
PLACE(EventRes, camBankCount, 0x2CEC);
PLACE(EventRes, actorCount, 0x2CF0);
PLACE(EventRes, motionStartCount, 0x2CF4);
PLACE(EventRes, ready, 0x2CF8);
PLACE(EventRes, pad2CF9, 0x2CF9);
SIZE(EventUI, 0xE0);
PLACE(EventUI, pad0, 0x0);
PLACE(EventUI, done, 0x34);
PLACE(EventUI, pad35, 0x35);
PLACE(EventUI, vtable, 0x44);
PLACE(EventUI, pad48, 0x48);
PLACE(EventUI, layout, 0x50);
PLACE(EventUI, state, 0xB0);
PLACE(EventUI, params, 0xC4);
PLACE(EventUI, padC6, 0xC6);
PLACE(EventUI, image, 0xC8);
PLACE(EventUI, motion, 0xCC);
PLACE(EventUI, partImage, 0xD0);
PLACE(EventUI, keepMotion, 0xD4);
PLACE(EventUI, padD5, 0xD5);
SIZE(EventUIParams, 0x2);
PLACE(EventUIParams, finished, 0x0);
PLACE(EventUIParams, shown, 0x1);
SIZE(FadeRect, 0x30);
PLACE(FadeRect, left, 0x0);
PLACE(FadeRect, top, 0x4);
PLACE(FadeRect, right, 0x8);
PLACE(FadeRect, bottom, 0xC);
PLACE(FadeRect, color, 0x10);
PLACE(FadeRect, baseColor, 0x14);
PLACE(FadeRect, frame, 0x18);
PLACE(FadeRect, duration, 0x1C);
PLACE(FadeRect, flags, 0x20);
PLACE(FadeRect, layer, 0x24);
PLACE(FadeRect, priority, 0x28);
PLACE(FadeRect, pad2C, 0x2C);
SIZE(FieldDialog, 0x180);
PLACE(FieldDialog, pad0, 0x0);
PLACE(FieldDialog, done, 0x34);
PLACE(FieldDialog, pad35, 0x35);
PLACE(FieldDialog, vtable, 0x44);
PLACE(FieldDialog, pad48, 0x48);
PLACE(FieldDialog, popup, 0x50);
PLACE(FieldDialog, choice, 0x154);
PLACE(FieldDialog, pad158, 0x158);
PLACE(FieldDialog, itemIcon, 0x168);
PLACE(FieldDialog, secondIcon, 0x16C);
PLACE(FieldDialog, pad170, 0x170);
SIZE(FieldDirectory, 0x380C);
PLACE(FieldDirectory, fileCount, 0x0);
PLACE(FieldDirectory, entries, 0x4);
PLACE(FieldDirectory, names, 0x1804);
PLACE(FieldDirectory, nameCount, 0x3804);
PLACE(FieldDirectory, hasServantVariant, 0x3808);
PLACE(FieldDirectory, hasSakuraVariant, 0x3809);
PLACE(FieldDirectory, pad380A, 0x380A);
SIZE(FieldFileEntry, 0x40);
PLACE(FieldFileEntry, type, 0x0);
PLACE(FieldFileEntry, name, 0x4);
SIZE(FieldFileList, 0x50);
PLACE(FieldFileList, count, 0x0);
PLACE(FieldFileList, pad4, 0x4);
PLACE(FieldFileList, entries, 0x10);
SIZE(FieldFog, 0x14);
PLACE(FieldFog, on, 0x0);
PLACE(FieldFog, color, 0x4);
PLACE(FieldFog, near, 0x8);
PLACE(FieldFog, far, 0xC);
PLACE(FieldFog, f10, 0x10);
SIZE(FieldMap, 0x80);
PLACE(FieldMap, models, 0x0);
PLACE(FieldMap, script, 0x4);
PLACE(FieldMap, hideEffects, 0x8);
PLACE(FieldMap, pad9, 0x9);
PLACE(FieldMap, bgParams, 0xC);
PLACE(FieldMap, bloom, 0x44);
PLACE(FieldMap, modelColors, 0x54);
PLACE(FieldMap, fadeLength, 0x60);
PLACE(FieldMap, fadeTime, 0x64);
PLACE(FieldMap, fadeFrom, 0x68);
PLACE(FieldMap, fadeTo, 0x6C);
PLACE(FieldMap, color, 0x70);
PLACE(FieldMap, extraFile, 0x74);
PLACE(FieldMap, mapId, 0x78);
PLACE(FieldMap, vtable, 0x7C);
SIZE(FieldMapPack, 0x200);
PLACE(FieldMapPack, pad00, 0x0);
PLACE(FieldMapPack, pak, 0x1C0);
SIZE(FieldModel, 0x49C);
PLACE(FieldModel, models, 0x0);
PLACE(FieldModel, name, 0x4);
PLACE(FieldModel, uvAnim, 0x24);
PLACE(FieldModel, pad44, 0x44);
PLACE(FieldModel, colorAnim, 0x48);
PLACE(FieldModel, pad4C, 0x4C);
PLACE(FieldModel, motion, 0x50);
PLACE(FieldModel, pad54, 0x54);
PLACE(FieldModel, materialAnim, 0x58);
PLACE(FieldModel, motions, 0x64);
PLACE(FieldModel, pad68, 0x68);
PLACE(FieldModel, paletteAnim, 0x70);
PLACE(FieldModel, category, 0x490);
PLACE(FieldModel, modelCount, 0x494);
PLACE(FieldModel, flags, 0x498);
SIZE(FieldModelInstance, 0x240);
PLACE(FieldModelInstance, model, 0x0);
PLACE(FieldModelInstance, used, 0x230);
PLACE(FieldModelInstance, pad231, 0x231);
SIZE(FieldObj, 0x240);
PLACE(FieldObj, f0, 0x0);
PLACE(FieldObj, speed, 0x4);
PLACE(FieldObj, f8, 0x8);
PLACE(FieldObj, fC, 0xC);
PLACE(FieldObj, drawCode, 0x10);
PLACE(FieldObj, frameCode, 0x14);
PLACE(FieldObj, pad18, 0x18);
PLACE(FieldObj, scriptBase, 0x44);
PLACE(FieldObj, varCount, 0x48);
PLACE(FieldObj, vars, 0x4C);
PLACE(FieldObj, pad50, 0x50);
PLACE(FieldObj, state, 0x54);
PLACE(FieldObj, pad58, 0x58);
PLACE(FieldObj, subScriptCount, 0x78);
PLACE(FieldObj, subScripts, 0x7C);
PLACE(FieldObj, pad80, 0x80);
PLACE(FieldObj, owner, 0xD4);
PLACE(FieldObj, padD8, 0xD8);
PLACE(FieldObj, follow, 0xDC);
PLACE(FieldObj, kind, 0xE0);
PLACE(FieldObj, scriptId, 0xE4);
PLACE(FieldObj, id, 0xE8);
PLACE(FieldObj, flags, 0xEC);
PLACE(FieldObj, drawFlags, 0xF0);
PLACE(FieldObj, markerId, 0xF4);
PLACE(FieldObj, serial, 0xF8);
PLACE(FieldObj, hitKind, 0xFC);
PLACE(FieldObj, hitParams, 0x100);
PLACE(FieldObj, effectKind, 0x10C);
PLACE(FieldObj, effectAmount, 0x110);
PLACE(FieldObj, effectOptions, 0x114);
PLACE(FieldObj, effectParam, 0x11C);
PLACE(FieldObj, name, 0x120);
PLACE(FieldObj, name2, 0x140);
PLACE(FieldObj, attachActorId, 0x160);
PLACE(FieldObj, attachBone, 0x164);
PLACE(FieldObj, model, 0x168);
PLACE(FieldObj, pad16C, 0x16C);
PLACE(FieldObj, position, 0x170);
PLACE(FieldObj, scale, 0x180);
PLACE(FieldObj, rotation, 0x190);
PLACE(FieldObj, shape, 0x1A0);
PLACE(FieldObj, radius, 0x1A4);
PLACE(FieldObj, drawDistance, 0x1A8);
PLACE(FieldObj, alpha, 0x1AC);
PLACE(FieldObj, alphaFrom, 0x1B0);
PLACE(FieldObj, alphaTo, 0x1B4);
PLACE(FieldObj, actor, 0x1B8);
PLACE(FieldObj, pad1BC, 0x1BC);
PLACE(FieldObj, moveTarget, 0x1C0);
PLACE(FieldObj, fadeFrame, 0x1D0);
PLACE(FieldObj, fadeFrames, 0x1D4);
PLACE(FieldObj, savedDrawFlags, 0x1D8);
PLACE(FieldObj, collisionData, 0x1DC);
PLACE(FieldObj, collision, 0x1E0);
PLACE(FieldObj, colorFrom, 0x1E4);
PLACE(FieldObj, colorTo, 0x1E8);
PLACE(FieldObj, colorTime, 0x1EC);
PLACE(FieldObj, colorDuration, 0x1F0);
PLACE(FieldObj, originalColor, 0x1F4);
PLACE(FieldObj, pad1F8, 0x1F8);
PLACE(FieldObj, moveTime, 0x200);
PLACE(FieldObj, moveDuration, 0x204);
PLACE(FieldObj, pad208, 0x208);
PLACE(FieldObj, moveFrom, 0x210);
PLACE(FieldObj, moveTo, 0x220);
PLACE(FieldObj, node, 0x230);
SIZE(FieldObjList, 0x238);
PLACE(FieldObjList, pad0, 0x0);
PLACE(FieldObjList, head, 0x230);
SIZE(FieldObjNode, 0x8);
PLACE(FieldObjNode, obj, 0x0);
PLACE(FieldObjNode, next, 0x4);
SIZE(FieldPack, 0x8);
PLACE(FieldPack, id, 0x0);
PLACE(FieldPack, pack, 0x4);
SIZE(FieldPackList, 0x8);
PLACE(FieldPackList, count, 0x0);
PLACE(FieldPackList, data, 0x4);
SIZE(FieldScene, 0x204);
PLACE(FieldScene, pad0, 0x0);
PLACE(FieldScene, children, 0x4);
PLACE(FieldScene, pad8, 0x8);
PLACE(FieldScene, done, 0x34);
PLACE(FieldScene, pad35, 0x35);
PLACE(FieldScene, vtable, 0x44);
PLACE(FieldScene, flags, 0x48);
PLACE(FieldScene, state, 0x4C);
PLACE(FieldScene, areaId, 0x50);
PLACE(FieldScene, pointTable, 0x54);
PLACE(FieldScene, pointNames, 0x58);
PLACE(FieldScene, scriptTable, 0x5C);
PLACE(FieldScene, pad60, 0x60);
PLACE(FieldScene, enemyRank, 0x64);
PLACE(FieldScene, enemyKind, 0x68);
PLACE(FieldScene, pad6C, 0x6C);
PLACE(FieldScene, subScript, 0x70);
PLACE(FieldScene, redEnemyWins, 0x74);
PLACE(FieldScene, screenTask, 0x78);
PLACE(FieldScene, pad7C, 0x7C);
PLACE(FieldScene, script, 0x80);
PLACE(FieldScene, battle, 0x160);
PLACE(FieldScene, f1EC, 0x1EC);
PLACE(FieldScene, skipNext, 0x1F0);
PLACE(FieldScene, padToggle, 0x1F1);
PLACE(FieldScene, pad1F2, 0x1F2);
PLACE(FieldScene, fadeOutFrames, 0x1F4);
PLACE(FieldScene, fadeInFrames, 0x1F8);
PLACE(FieldScene, whiteFade, 0x1FC);
PLACE(FieldScene, scriptFlag, 0x200);
PLACE(FieldScene, pad201, 0x201);
SIZE(FieldSettings, 0x48);
PLACE(FieldSettings, wave, 0x0);
PLACE(FieldSettings, fog, 0x24);
PLACE(FieldSettings, bloomOn, 0x38);
PLACE(FieldSettings, bloomBrightness, 0x3C);
PLACE(FieldSettings, bloomSmoothing, 0x40);
PLACE(FieldSettings, bloomAlpha, 0x44);
SIZE(FieldStatus, 0x20);
PLACE(FieldStatus, kind, 0x0);
PLACE(FieldStatus, charaMsg, 0x4);
PLACE(FieldStatus, count, 0x8);
PLACE(FieldStatus, flags, 0xC);
PLACE(FieldStatus, timer, 0x10);
PLACE(FieldStatus, node, 0x14);
SIZE(FieldWave, 0x24);
PLACE(FieldWave, on, 0x0);
PLACE(FieldWave, amplitude, 0x4);
PLACE(FieldWave, speed, 0x8);
PLACE(FieldWave, phase, 0xC);
PLACE(FieldWave, step, 0x10);
PLACE(FieldWave, color, 0x14);
PLACE(FieldWave, flash, 0x18);
PLACE(FieldWave, fade, 0x1C);
PLACE(FieldWave, steps, 0x20);
SIZE(FileBuffer, 0x1C);
PLACE(FileBuffer, data, 0x0);
PLACE(FileBuffer, f4, 0x4);
PLACE(FileBuffer, flags, 0x8);
PLACE(FileBuffer, fC, 0xC);
PLACE(FileBuffer, fD, 0xD);
PLACE(FileBuffer, padE, 0xE);
PLACE(FileBuffer, alignment, 0x10);
PLACE(FileBuffer, heapId, 0x14);
PLACE(FileBuffer, vtable, 0x18);
SIZE(FileRef, 0xC);
PLACE(FileRef, data, 0x0);
PLACE(FileRef, size, 0x4);
PLACE(FileRef, flags, 0x8);
SIZE(FileTask, 0x70);
PLACE(FileTask, name, 0x0);
PLACE(FileTask, flags, 0x40);
PLACE(FileTask, state, 0x44);
PLACE(FileTask, size, 0x48);
PLACE(FileTask, data, 0x50);
PLACE(FileTask, heap, 0x54);
PLACE(FileTask, create, 0x58);
PLACE(FileTask, release, 0x5C);
PLACE(FileTask, link, 0x60);
SIZE(FloatKey, 0xC);
PLACE(FloatKey, frame, 0x0);
PLACE(FloatKey, jump, 0x2);
PLACE(FloatKey, curve, 0x3);
PLACE(FloatKey, tag, 0x4);
PLACE(FloatKey, value, 0x8);
SIZE(ForceKey, 0x18);
PLACE(ForceKey, frame, 0x0);
PLACE(ForceKey, jump, 0x2);
PLACE(ForceKey, curve, 0x3);
PLACE(ForceKey, tag, 0x4);
PLACE(ForceKey, force, 0x8);
PLACE(ForceKey, strength, 0x14);
SIZE(ForceKeyAnim, 0x20);
PLACE(ForceKeyAnim, time, 0x0);
PLACE(ForceKeyAnim, flags, 0x4);
PLACE(ForceKeyAnim, key, 0x5);
PLACE(ForceKeyAnim, pad6, 0x6);
PLACE(ForceKeyAnim, force, 0x8);
PLACE(ForceKeyAnim, strength, 0x14);
PLACE(ForceKeyAnim, angle, 0x18);
PLACE(ForceKeyAnim, strengthScale, 0x1C);
SIZE(Gallery, 0x1E0);
PLACE(Gallery, pad00, 0x0);
PLACE(Gallery, layout, 0x50);
PLACE(Gallery, surface, 0xB0);
PLACE(Gallery, sequence, 0x100);
PLACE(Gallery, pad134, 0x134);
PLACE(Gallery, texList, 0x1A4);
PLACE(Gallery, pad1C4, 0x1C4);
PLACE(Gallery, voiceId, 0x1D0);
PLACE(Gallery, delay, 0x1D4);
SIZE(GalleryChoice, 0x14);
PLACE(GalleryChoice, flag, 0x0);
PLACE(GalleryChoice, resource, 0x4);
PLACE(GalleryChoice, pad08, 0x8);
SIZE(GalleryList, 0x100);
PLACE(GalleryList, entries, 0x0);
PLACE(GalleryList, ids, 0x90);
PLACE(GalleryList, variants, 0xB4);
PLACE(GalleryList, images, 0xD8);
PLACE(GalleryList, count, 0xFC);
SIZE(GalleryPart, 0x14);
PLACE(GalleryPart, name, 0x0);
PLACE(GalleryPart, f4, 0x4);
PLACE(GalleryPart, choices, 0x8);
PLACE(GalleryPart, count, 0xC);
PLACE(GalleryPart, movie, 0x10);
SIZE(GalleryScreen, 0x1E0);
PLACE(GalleryScreen, pad0, 0x0);
PLACE(GalleryScreen, done, 0x34);
PLACE(GalleryScreen, pad35, 0x35);
PLACE(GalleryScreen, vtable, 0x44);
PLACE(GalleryScreen, pad48, 0x48);
PLACE(GalleryScreen, layout, 0x50);
PLACE(GalleryScreen, image, 0xB0);
PLACE(GalleryScreen, state, 0x100);
PLACE(GalleryScreen, params, 0x114);
PLACE(GalleryScreen, pad134, 0x134);
PLACE(GalleryScreen, indicator, 0x140);
PLACE(GalleryScreen, f1A0, 0x1A0);
PLACE(GalleryScreen, textures, 0x1A4);
PLACE(GalleryScreen, text, 0x1C4);
PLACE(GalleryScreen, voiceId, 0x1D0);
PLACE(GalleryScreen, delay, 0x1D4);
PLACE(GalleryScreen, pad1D8, 0x1D8);
SIZE(GalleryScreenParams, 0x20);
PLACE(GalleryScreenParams, column, 0x0);
PLACE(GalleryScreenParams, row, 0x4);
PLACE(GalleryScreenParams, image, 0x8);
PLACE(GalleryScreenParams, motion, 0xC);
PLACE(GalleryScreenParams, option, 0x10);
PLACE(GalleryScreenParams, index, 0x14);
PLACE(GalleryScreenParams, voice, 0x18);
PLACE(GalleryScreenParams, active, 0x1C);
PLACE(GalleryScreenParams, variant, 0x1D);
SIZE(GallerySelection, 0x20);
PLACE(GallerySelection, first, 0x0);
PLACE(GallerySelection, second, 0x4);
PLACE(GallerySelection, image, 0x8);
PLACE(GallerySelection, motion, 0xC);
PLACE(GallerySelection, option, 0x10);
PLACE(GallerySelection, index, 0x14);
PLACE(GallerySelection, voice, 0x18);
PLACE(GallerySelection, active, 0x1C);
PLACE(GallerySelection, variant, 0x1D);
SIZE(GallerySequence, 0x34);
PLACE(GallerySequence, pad00, 0x0);
PLACE(GallerySequence, phase, 0x10);
PLACE(GallerySequence, selection, 0x14);
SIZE(GalleryTexList, 0x20);
PLACE(GalleryTexList, textures, 0x0);
PLACE(GalleryTexList, flags, 0x10);
PLACE(GalleryTexList, count, 0x14);
PLACE(GalleryTexList, current, 0x18);
PLACE(GalleryTexList, f1C, 0x1C);
SIZE(GameCamera, 0x590);
PLACE(GameCamera, pad0, 0x0);
PLACE(GameCamera, vtable, 0x44);
PLACE(GameCamera, flags, 0x48);
PLACE(GameCamera, pad4C, 0x4C);
PLACE(GameCamera, camera, 0x50);
PLACE(GameCamera, mode, 0x320);
PLACE(GameCamera, prevMode, 0x324);
PLACE(GameCamera, pad328, 0x328);
PLACE(GameCamera, target, 0x330);
PLACE(GameCamera, eye, 0x340);
PLACE(GameCamera, up, 0x350);
PLACE(GameCamera, pathTargetOffset, 0x360);
PLACE(GameCamera, pathEyeBase, 0x370);
PLACE(GameCamera, angles, 0x380);
PLACE(GameCamera, distance, 0x390);
PLACE(GameCamera, smoothDistance, 0x394);
PLACE(GameCamera, eyeHeight, 0x398);
PLACE(GameCamera, targetHeight, 0x39C);
PLACE(GameCamera, goalYaw, 0x3A0);
PLACE(GameCamera, followRate, 0x3A4);
PLACE(GameCamera, yawMin, 0x3A8);
PLACE(GameCamera, yawMax, 0x3AC);
PLACE(GameCamera, smoothYaw, 0x3B0);
PLACE(GameCamera, smoothYawGoal, 0x3B4);
PLACE(GameCamera, smoothFrame, 0x3B8);
PLACE(GameCamera, actorKind, 0x3BC);
PLACE(GameCamera, eyeOffset, 0x3C0);
PLACE(GameCamera, pathId, 0x3D0);
PLACE(GameCamera, approachFrames, 0x3D4);
PLACE(GameCamera, modeFrames, 0x3D8);
PLACE(GameCamera, battleMode, 0x3DC);
PLACE(GameCamera, prevBattleMode, 0x3E0);
PLACE(GameCamera, aroundAngle, 0x3E4);
PLACE(GameCamera, viewMode, 0x3E8);
PLACE(GameCamera, viewSide, 0x3EC);
PLACE(GameCamera, pad3ED, 0x3ED);
PLACE(GameCamera, viewKind, 0x3F0);
PLACE(GameCamera, shotId, 0x3F4);
PLACE(GameCamera, pad3F8, 0x3F8);
PLACE(GameCamera, shotForward, 0x400);
PLACE(GameCamera, shotFrame, 0x410);
PLACE(GameCamera, pad414, 0x414);
PLACE(GameCamera, shotEye, 0x420);
PLACE(GameCamera, shotTarget, 0x430);
PLACE(GameCamera, shotPriority, 0x440);
PLACE(GameCamera, lastRandomShot, 0x444);
PLACE(GameCamera, blendShots, 0x448);
PLACE(GameCamera, blendRates, 0x468);
PLACE(GameCamera, pad488, 0x488);
PLACE(GameCamera, moveFromEye, 0x490);
PLACE(GameCamera, moveFromTarget, 0x4A0);
PLACE(GameCamera, moveToEye, 0x4B0);
PLACE(GameCamera, moveToTarget, 0x4C0);
PLACE(GameCamera, moveFrame, 0x4D0);
PLACE(GameCamera, moveFrames, 0x4D4);
PLACE(GameCamera, moveEase, 0x4D8);
PLACE(GameCamera, moveDone, 0x4DC);
PLACE(GameCamera, pad4DD, 0x4DD);
PLACE(GameCamera, shakeEye, 0x4E0);
PLACE(GameCamera, shakeTarget, 0x4F0);
PLACE(GameCamera, shakeFrame, 0x500);
PLACE(GameCamera, shakeFrames, 0x504);
PLACE(GameCamera, shakeX, 0x508);
PLACE(GameCamera, shakeY, 0x50C);
PLACE(GameCamera, shakeMode, 0x510);
PLACE(GameCamera, f514, 0x514);
PLACE(GameCamera, f518, 0x518);
PLACE(GameCamera, f51C, 0x51C);
PLACE(GameCamera, f520, 0x520);
PLACE(GameCamera, shakeForever, 0x524);
PLACE(GameCamera, pad525, 0x525);
PLACE(GameCamera, orbitXFrames, 0x528);
PLACE(GameCamera, orbitYFrames, 0x52C);
PLACE(GameCamera, orbitXStep, 0x530);
PLACE(GameCamera, orbitYStep, 0x534);
PLACE(GameCamera, dollyFrames, 0x538);
PLACE(GameCamera, dollyStep, 0x53C);
PLACE(GameCamera, roll, 0x540);
PLACE(GameCamera, rollStep, 0x544);
PLACE(GameCamera, rollFrames, 0x548);
PLACE(GameCamera, fov, 0x54C);
PLACE(GameCamera, fovStep, 0x550);
PLACE(GameCamera, fovFrames, 0x554);
PLACE(GameCamera, camAnimTime, 0x558);
PLACE(GameCamera, camAnim, 0x55C);
PLACE(GameCamera, camAnimPaused, 0x560);
PLACE(GameCamera, camAnimLoop, 0x561);
PLACE(GameCamera, pad562, 0x562);
PLACE(GameCamera, moveTarget, 0x570);
PLACE(GameCamera, moveYaw, 0x580);
PLACE(GameCamera, moveScale, 0x584);
PLACE(GameCamera, pad588, 0x588);
SIZE(GameFlagGuard, 0x1);
PLACE(GameFlagGuard, wasSet, 0x0);
SIZE(GameFlow, 0x18);
PLACE(GameFlow, scene, 0x0);
PLACE(GameFlow, phase, 0x4);
PLACE(GameFlow, onClose, 0x8);
PLACE(GameFlow, onOpened, 0xC);
PLACE(GameFlow, loadScene, 0x10);
PLACE(GameFlow, loadPhase, 0x14);
SIZE(GameOver, 0x1B0);
PLACE(GameOver, pad0, 0x0);
PLACE(GameOver, done, 0x34);
PLACE(GameOver, pad35, 0x35);
PLACE(GameOver, vtable, 0x44);
PLACE(GameOver, mob, 0x48);
PLACE(GameOver, loadMob, 0x4C);
PLACE(GameOver, flags, 0x50);
PLACE(GameOver, step, 0x54);
PLACE(GameOver, choice, 0x58);
PLACE(GameOver, state, 0x5C);
PLACE(GameOver, loadStep, 0x60);
PLACE(GameOver, pad64, 0x64);
PLACE(GameOver, dialog, 0x70);
PLACE(GameOver, text, 0x1A0);
PLACE(GameOver, pad1AC, 0x1AC);
SIZE(GameOverScene, 0x48);
PLACE(GameOverScene, pad0, 0x0);
PLACE(GameOverScene, done, 0x34);
PLACE(GameOverScene, pad35, 0x35);
PLACE(GameOverScene, vtable, 0x44);
SIZE(GameState, 0x5C);
PLACE(GameState, pauseMode, 0x0);
PLACE(GameState, flags, 0x4);
PLACE(GameState, nextArea, 0x8);
PLACE(GameState, fC, 0xC);
PLACE(GameState, entryPoint, 0x10);
PLACE(GameState, fieldId, 0x14);
PLACE(GameState, startArea, 0x18);
PLACE(GameState, area, 0x1C);
PLACE(GameState, f20, 0x20);
PLACE(GameState, serial, 0x24);
PLACE(GameState, aiValue, 0x28);
PLACE(GameState, nextState, 0x2C);
PLACE(GameState, demoId, 0x30);
PLACE(GameState, screenParams, 0x34);
SIZE(Gauge, 0x40);
PLACE(Gauge, x, 0x0);
PLACE(Gauge, y, 0x4);
PLACE(Gauge, pad8, 0x8);
PLACE(Gauge, width, 0x10);
PLACE(Gauge, height, 0x14);
PLACE(Gauge, pad18, 0x18);
PLACE(Gauge, rate, 0x20);
PLACE(Gauge, image, 0x24);
PLACE(Gauge, layer, 0x28);
PLACE(Gauge, priority, 0x2C);
PLACE(Gauge, color, 0x30);
PLACE(Gauge, pad34, 0x34);
SIZE(GfxCircleCmd, 0x30);
PLACE(GfxCircleCmd, type, 0x0);
PLACE(GfxCircleCmd, next, 0x4);
PLACE(GfxCircleCmd, centerX, 0x8);
PLACE(GfxCircleCmd, centerY, 0xC);
PLACE(GfxCircleCmd, scaleX, 0x10);
PLACE(GfxCircleCmd, scaleY, 0x14);
PLACE(GfxCircleCmd, radius, 0x18);
PLACE(GfxCircleCmd, segments, 0x1C);
PLACE(GfxCircleCmd, texture, 0x20);
PLACE(GfxCircleCmd, blend, 0x24);
PLACE(GfxCircleCmd, centerColor, 0x28);
PLACE(GfxCircleCmd, edgeColor, 0x2C);
SIZE(GfxCmd, 0x14);
PLACE(GfxCmd, type, 0x0);
PLACE(GfxCmd, next, 0x4);
PLACE(GfxCmd, value, 0x8);
PLACE(GfxCmd, fC, 0xC);
PLACE(GfxCmd, f10, 0x10);
SIZE(GfxCmdLink, 0x8);
PLACE(GfxCmdLink, type, 0x0);
PLACE(GfxCmdLink, next, 0x4);
SIZE(GfxCmdList, 0x8);
PLACE(GfxCmdList, heads, 0x0);
PLACE(GfxCmdList, tails, 0x4);
SIZE(GfxLight, 0x14);
PLACE(GfxLight, index, 0x0);
PLACE(GfxLight, type, 0x1);
PLACE(GfxLight, components, 0x2);
PLACE(GfxLight, pad3, 0x3);
PLACE(GfxLight, color, 0x4);
PLACE(GfxLight, x, 0x8);
PLACE(GfxLight, y, 0xC);
PLACE(GfxLight, z, 0x10);
SIZE(GfxPolyCmd, 0x20);
PLACE(GfxPolyCmd, type, 0x0);
PLACE(GfxPolyCmd, next, 0x4);
PLACE(GfxPolyCmd, dx, 0x8);
PLACE(GfxPolyCmd, dy, 0xC);
PLACE(GfxPolyCmd, flip, 0x10);
PLACE(GfxPolyCmd, texture, 0x14);
PLACE(GfxPolyCmd, blend, 0x18);
PLACE(GfxPolyCmd, vertices, 0x1C);
SIZE(GfxQuadCmd, 0x80);
PLACE(GfxQuadCmd, type, 0x0);
PLACE(GfxQuadCmd, next, 0x4);
PLACE(GfxQuadCmd, offsetX, 0x8);
PLACE(GfxQuadCmd, offsetY, 0xC);
PLACE(GfxQuadCmd, flip, 0x10);
PLACE(GfxQuadCmd, texture, 0x14);
PLACE(GfxQuadCmd, blend, 0x18);
PLACE(GfxQuadCmd, vertices, 0x1C);
PLACE(GfxQuadCmd, pad7C, 0x7C);
SIZE(GfxRectCmd, 0x18);
PLACE(GfxRectCmd, type, 0x0);
PLACE(GfxRectCmd, next, 0x4);
PLACE(GfxRectCmd, x0, 0x8);
PLACE(GfxRectCmd, y0, 0xC);
PLACE(GfxRectCmd, x1, 0x10);
PLACE(GfxRectCmd, y1, 0x14);
SIZE(GfxRingCmd, 0x34);
PLACE(GfxRingCmd, type, 0x0);
PLACE(GfxRingCmd, next, 0x4);
PLACE(GfxRingCmd, centerX, 0x8);
PLACE(GfxRingCmd, centerY, 0xC);
PLACE(GfxRingCmd, scaleX, 0x10);
PLACE(GfxRingCmd, scaleY, 0x14);
PLACE(GfxRingCmd, radius, 0x18);
PLACE(GfxRingCmd, radius2, 0x1C);
PLACE(GfxRingCmd, segments, 0x20);
PLACE(GfxRingCmd, texture, 0x24);
PLACE(GfxRingCmd, blend, 0x28);
PLACE(GfxRingCmd, color, 0x2C);
PLACE(GfxRingCmd, color2, 0x30);
SIZE(GfxSpriteCmd, 0x2C);
PLACE(GfxSpriteCmd, type, 0x0);
PLACE(GfxSpriteCmd, next, 0x4);
PLACE(GfxSpriteCmd, centerX, 0x8);
PLACE(GfxSpriteCmd, centerY, 0xC);
PLACE(GfxSpriteCmd, scaleX, 0x10);
PLACE(GfxSpriteCmd, scaleY, 0x14);
PLACE(GfxSpriteCmd, rotation, 0x18);
PLACE(GfxSpriteCmd, flip, 0x1C);
PLACE(GfxSpriteCmd, texture, 0x20);
PLACE(GfxSpriteCmd, blend, 0x24);
PLACE(GfxSpriteCmd, color, 0x28);
SIZE(GfxTextCmd, 0x58);
PLACE(GfxTextCmd, type, 0x0);
PLACE(GfxTextCmd, next, 0x4);
PLACE(GfxTextCmd, x, 0x8);
PLACE(GfxTextCmd, y, 0xC);
PLACE(GfxTextCmd, scaleX, 0x10);
PLACE(GfxTextCmd, scaleY, 0x14);
PLACE(GfxTextCmd, blend, 0x18);
PLACE(GfxTextCmd, image, 0x1C);
PLACE(GfxTextCmd, glyphCount, 0x20);
PLACE(GfxTextCmd, wrap, 0x24);
PLACE(GfxTextCmd, align, 0x28);
PLACE(GfxTextCmd, color, 0x2C);
PLACE(GfxTextCmd, fadeSpan, 0x30);
PLACE(GfxTextCmd, charDelay, 0x34);
PLACE(GfxTextCmd, time, 0x38);
PLACE(GfxTextCmd, charWidth, 0x3C);
PLACE(GfxTextCmd, charHeight, 0x40);
PLACE(GfxTextCmd, charTimes, 0x44);
PLACE(GfxTextCmd, text, 0x48);
PLACE(GfxTextCmd, vertices, 0x4C);
PLACE(GfxTextCmd, font, 0x50);
PLACE(GfxTextCmd, rubyFont, 0x54);
SIZE(GlyphMap, 0x10);
PLACE(GlyphMap, table, 0x0);
PLACE(GlyphMap, cellWidth, 0x4);
PLACE(GlyphMap, cellHeight, 0x8);
PLACE(GlyphMap, padC, 0xC);
SIZE(HiddenRequest, 0x18);
PLACE(HiddenRequest, actor, 0x0);
PLACE(HiddenRequest, hidden, 0x4);
PLACE(HiddenRequest, othersOnly, 0x8);
PLACE(HiddenRequest, node, 0xC);
SIZE(HiddenRequestLink, 0xC);
PLACE(HiddenRequestLink, request, 0x0);
PLACE(HiddenRequestLink, next, 0x4);
PLACE(HiddenRequestLink, prev, 0x8);
SIZE(HitEffectParams, 0x40);
PLACE(HitEffectParams, frame, 0x0);
PLACE(HitEffectParams, source, 0x4);
PLACE(HitEffectParams, sound, 0x8);
PLACE(HitEffectParams, bone, 0xC);
PLACE(HitEffectParams, effect, 0x10);
PLACE(HitEffectParams, addsEffect, 0x14);
PLACE(HitEffectParams, action, 0x18);
PLACE(HitEffectParams, position, 0x20);
PLACE(HitEffectParams, applies, 0x30);
PLACE(HitEffectParams, mode, 0x31);
SIZE(HitEffectTotal, 0x14);
PLACE(HitEffectTotal, count, 0x0);
PLACE(HitEffectTotal, turns, 0x4);
PLACE(HitEffectTotal, values, 0xC);
SIZE(HitEffects, 0x98);
PLACE(HitEffects, source, 0x0);
PLACE(HitEffects, target, 0x4);
PLACE(HitEffects, slot, 0x8);
PLACE(HitEffects, hpDrain, 0xC);
PLACE(HitEffects, mpDrain, 0x20);
PLACE(HitEffects, stun, 0x34);
PLACE(HitEffects, effect15, 0x48);
PLACE(HitEffects, charge, 0x5C);
PLACE(HitEffects, effect17, 0x70);
PLACE(HitEffects, effect34, 0x84);
SIZE(HudHelp, 0x10);
PLACE(HudHelp, frame, 0x0);
PLACE(HudHelp, side, 0x4);
PLACE(HudHelp, text, 0x8);
PLACE(HudHelp, kind, 0xC);
SIZE(HudMark, 0x8);
PLACE(HudMark, on, 0x0);
PLACE(HudMark, time, 0x4);
SIZE(HudMarker, 0x20);
PLACE(HudMarker, on, 0x0);
PLACE(HudMarker, unit, 0x4);
PLACE(HudMarker, x, 0x8);
PLACE(HudMarker, y, 0xC);
PLACE(HudMarker, z, 0x10);
PLACE(HudMarker, next, 0x14);
PLACE(HudMarker, value, 0x18);
PLACE(HudMarker, digits, 0x1C);
SIZE(HudSlot, 0x14);
PLACE(HudSlot, chain, 0x0);
PLACE(HudSlot, kind, 0x4);
PLACE(HudSlot, time, 0x8);
PLACE(HudSlot, state, 0xC);
PLACE(HudSlot, once, 0x10);
SIZE(HudText, 0x10);
PLACE(HudText, text, 0x0);
PLACE(HudText, f4, 0x4);
PLACE(HudText, step, 0x8);
PLACE(HudText, frames, 0xC);
SIZE(HudTurn, 0xC);
PLACE(HudTurn, id, 0x0);
PLACE(HudTurn, time, 0x4);
PLACE(HudTurn, state, 0x8);
SIZE(HuntingGet, 0x5C);
PLACE(HuntingGet, pad0, 0x0);
PLACE(HuntingGet, done, 0x34);
PLACE(HuntingGet, pad35, 0x35);
PLACE(HuntingGet, vtable, 0x44);
PLACE(HuntingGet, mob, 0x48);
PLACE(HuntingGet, flags, 0x4C);
PLACE(HuntingGet, state, 0x50);
PLACE(HuntingGet, phase, 0x54);
PLACE(HuntingGet, step, 0x58);
SIZE(HuntingHud, 0x1B0);
PLACE(HuntingHud, pad0, 0x0);
PLACE(HuntingHud, done, 0x34);
PLACE(HuntingHud, pad35, 0x35);
PLACE(HuntingHud, vtable, 0x44);
PLACE(HuntingHud, flags, 0x48);
PLACE(HuntingHud, pad4C, 0x4C);
SIZE(IconMenu, 0x190C);
PLACE(IconMenu, pad00, 0x0);
PLACE(IconMenu, icons, 0x6D0);
PLACE(IconMenu, pad860, 0x860);
PLACE(IconMenu, selection, 0x1224);
PLACE(IconMenu, pad1228, 0x1228);
PLACE(IconMenu, records, 0x1320);
PLACE(IconMenu, images, 0x1904);
SIZE(IfModel, 0x5C);
PLACE(IfModel, pad0, 0x0);
PLACE(IfModel, done, 0x34);
PLACE(IfModel, pad35, 0x35);
PLACE(IfModel, vtable, 0x44);
PLACE(IfModel, mob, 0x48);
PLACE(IfModel, modelId, 0x4C);
PLACE(IfModel, state, 0x50);
PLACE(IfModel, loop, 0x54);
PLACE(IfModel, priority, 0x58);
SIZE(InfoMatPop, 0x230);
PLACE(InfoMatPop, pad0, 0x0);
PLACE(InfoMatPop, done, 0x34);
PLACE(InfoMatPop, pad35, 0x35);
PLACE(InfoMatPop, vtable, 0x44);
PLACE(InfoMatPop, pad48, 0x48);
PLACE(InfoMatPop, layout, 0x50);
PLACE(InfoMatPop, icons, 0xB0);
PLACE(InfoMatPop, state, 0x1F0);
PLACE(InfoMatPop, pad204, 0x204);
PLACE(InfoMatPop, text, 0x208);
PLACE(InfoMatPop, level, 0x214);
PLACE(InfoMatPop, delay, 0x218);
PLACE(InfoMatPop, iconCount, 0x21C);
PLACE(InfoMatPop, kind, 0x220);
PLACE(InfoMatPop, f224, 0x224);
PLACE(InfoMatPop, pad228, 0x228);
SIZE(InfoMatrix, 0x6260);
PLACE(InfoMatrix, pad0, 0x0);
PLACE(InfoMatrix, done, 0x34);
PLACE(InfoMatrix, pad35, 0x35);
PLACE(InfoMatrix, vtable, 0x44);
PLACE(InfoMatrix, pad48, 0x48);
PLACE(InfoMatrix, layout, 0x50);
PLACE(InfoMatrix, tabLayout, 0xB0);
PLACE(InfoMatrix, mainLayout, 0x110);
PLACE(InfoMatrix, layout170, 0x170);
PLACE(InfoMatrix, charaIcons, 0x1D0);
PLACE(InfoMatrix, numbers, 0x450);
PLACE(InfoMatrix, icons, 0x6D0);
PLACE(InfoMatrix, surfaces860, 0x860);
PLACE(InfoMatrix, surfacesAE0, 0xAE0);
PLACE(InfoMatrix, surfacesEF0, 0xEF0);
PLACE(InfoMatrix, surfacesFE0, 0xFE0);
PLACE(InfoMatrix, matrixIcon, 0x10D0);
PLACE(InfoMatrix, surfaces1120, 0x1120);
PLACE(InfoMatrix, state, 0x1210);
PLACE(InfoMatrix, params, 0x1224);
PLACE(InfoMatrix, pad1234, 0x1234);
PLACE(InfoMatrix, indicator1240, 0x1240);
PLACE(InfoMatrix, indicator12A0, 0x12A0);
PLACE(InfoMatrix, openStep, 0x1300);
PLACE(InfoMatrix, tab, 0x1304);
PLACE(InfoMatrix, viewMode, 0x1308);
PLACE(InfoMatrix, charaPanelState, 0x130C);
PLACE(InfoMatrix, openedFromGame, 0x1310);
PLACE(InfoMatrix, text, 0x1314);
PLACE(InfoMatrix, rules, 0x1320);
PLACE(InfoMatrix, head, 0x1384);
PLACE(InfoMatrix, lines, 0x1404);
PLACE(InfoMatrix, f1904, 0x1904);
PLACE(InfoMatrix, pad1909, 0x1909);
PLACE(InfoMatrix, texts, 0x190C);
PLACE(InfoMatrix, current, 0x192C);
PLACE(InfoMatrix, groups, 0x213C);
PLACE(InfoMatrix, pad61BC, 0x61BC);
PLACE(InfoMatrix, scrollBar, 0x61C0);
PLACE(InfoMatrix, level, 0x6250);
PLACE(InfoMatrix, startChara, 0x6254);
PLACE(InfoMatrix, tabMoving, 0x6258);
PLACE(InfoMatrix, pad6259, 0x6259);
SIZE(InfoMatrixFiles, 0x48);
PLACE(InfoMatrixFiles, records, 0x0);
PLACE(InfoMatrixFiles, models, 0x8);
PLACE(InfoMatrixFiles, images, 0x28);
SIZE(InfoMatrixParams, 0x10);
PLACE(InfoMatrixParams, chara, 0x0);
PLACE(InfoMatrixParams, scroll, 0x4);
PLACE(InfoMatrixParams, slot, 0x8);
PLACE(InfoMatrixParams, finished, 0xC);
PLACE(InfoMatrixParams, fD, 0xD);
SIZE(InfoMatrixText, 0x18444);
PLACE(InfoMatrixText, id, 0x0);
PLACE(InfoMatrixText, pages, 0x4);
PLACE(InfoMatrixText, titles, 0x18004);
SIZE(Install, 0x5A4);
PLACE(Install, size, 0x0);
PLACE(Install, language, 0x4);
PLACE(Install, buttonSwap, 0x8);
PLACE(Install, graphicsThread, 0xC);
PLACE(Install, accessThread, 0x10);
PLACE(Install, fontThread, 0x14);
PLACE(Install, soundThread, 0x18);
PLACE(Install, result, 0x1C);
PLACE(Install, pad20, 0x20);
PLACE(Install, active, 0x30);
PLACE(Install, pad34, 0x34);
PLACE(Install, parentalLevel, 0x558);
PLACE(Install, pad559, 0x559);
PLACE(Install, currentFile, 0x590);
PLACE(Install, currentIndex, 0x594);
PLACE(Install, entries, 0x598);
PLACE(Install, entryCount, 0x59C);
PLACE(Install, status, 0x5A0);
SIZE(InstallNotice, 0xA0);
PLACE(InstallNotice, pad0, 0x0);
PLACE(InstallNotice, done, 0x34);
PLACE(InstallNotice, pad35, 0x35);
PLACE(InstallNotice, vtable, 0x44);
PLACE(InstallNotice, state, 0x48);
PLACE(InstallNotice, pad4C, 0x4C);
PLACE(InstallNotice, surface, 0x50);
SIZE(InstallTask, 0x5F0);
PLACE(InstallTask, pad0, 0x0);
PLACE(InstallTask, done, 0x34);
PLACE(InstallTask, pad35, 0x35);
PLACE(InstallTask, vtable, 0x44);
PLACE(InstallTask, install, 0x48);
PLACE(InstallTask, pad5EC, 0x5EC);
SIZE(IntRing, 0x10);
PLACE(IntRing, data, 0x0);
PLACE(IntRing, size, 0x4);
PLACE(IntRing, index, 0x8);
PLACE(IntRing, vtable, 0xC);
SIZE(InvSlot, 0x8);
PLACE(InvSlot, flags, 0x0);
PLACE(InvSlot, count, 0x4);
SIZE(ItemMenu, 0xAD0);
PLACE(ItemMenu, pad0, 0x0);
PLACE(ItemMenu, done, 0x34);
PLACE(ItemMenu, pad35, 0x35);
PLACE(ItemMenu, vtable, 0x44);
PLACE(ItemMenu, pad48, 0x48);
PLACE(ItemMenu, layout, 0x50);
PLACE(ItemMenu, rows, 0xB0);
PLACE(ItemMenu, icons, 0x830);
PLACE(ItemMenu, indicator, 0x970);
PLACE(ItemMenu, itemCursor, 0x9D0);
PLACE(ItemMenu, equipCursor, 0x9DC);
PLACE(ItemMenu, pad9E8, 0x9E8);
PLACE(ItemMenu, scrollBar, 0x9F0);
PLACE(ItemMenu, text, 0xA80);
PLACE(ItemMenu, state, 0xA8C);
PLACE(ItemMenu, params, 0xAA0);
PLACE(ItemMenu, tab, 0xABC);
PLACE(ItemMenu, helpTab, 0xAC0);
PLACE(ItemMenu, finished, 0xAC4);
PLACE(ItemMenu, padAC5, 0xAC5);
SIZE(ItemMenuIcon, 0xA0);
PLACE(ItemMenuIcon, surface0, 0x0);
PLACE(ItemMenuIcon, surface50, 0x50);
SIZE(ItemMenuParams, 0x1C);
PLACE(ItemMenuParams, itemScroll, 0x0);
PLACE(ItemMenuParams, itemRow, 0x4);
PLACE(ItemMenuParams, equipScroll, 0x8);
PLACE(ItemMenuParams, equipRow, 0xC);
PLACE(ItemMenuParams, f10, 0x10);
PLACE(ItemMenuParams, f14, 0x14);
PLACE(ItemMenuParams, started, 0x18);
SIZE(ItemMenuRow, 0x140);
PLACE(ItemMenuRow, icon, 0x0);
PLACE(ItemMenuRow, icon2, 0x50);
PLACE(ItemMenuRow, equippedMark, 0xA0);
PLACE(ItemMenuRow, surfaceF0, 0xF0);
SIZE(ItemParam, 0xE4);
PLACE(ItemParam, category, 0x0);
PLACE(ItemParam, id, 0x4);
PLACE(ItemParam, name, 0x8);
PLACE(ItemParam, targetKind, 0x20);
PLACE(ItemParam, target, 0x24);
PLACE(ItemParam, pad28, 0x28);
PLACE(ItemParam, effectOp, 0x30);
PLACE(ItemParam, value, 0x34);
PLACE(ItemParam, pad38, 0x38);
PLACE(ItemParam, effect1, 0x3C);
PLACE(ItemParam, effect2, 0x40);
PLACE(ItemParam, pad44, 0x44);
PLACE(ItemParam, scope, 0x54);
PLACE(ItemParam, rank, 0x58);
PLACE(ItemParam, price, 0x5C);
PLACE(ItemParam, sellPrice, 0x60);
PLACE(ItemParam, help, 0x64);
PLACE(ItemParam, help2, 0x94);
PLACE(ItemParam, padC4, 0xC4);
SIZE(ItemTable, 0x8);
PLACE(ItemTable, count, 0x0);
PLACE(ItemTable, items, 0x4);
SIZE(KeyAnim, 0x8);
PLACE(KeyAnim, time, 0x0);
PLACE(KeyAnim, flags, 0x4);
PLACE(KeyAnim, key, 0x5);
PLACE(KeyAnim, pad6, 0x6);
SIZE(LIterBase, 0x4);
PLACE(LIterBase, node, 0x0);
SIZE(LNode, 0x8);
PLACE(LNode, next, 0x0);
PLACE(LNode, prev, 0x4);
SIZE(Layout, 0x60);
PLACE(Layout, mob, 0x0);
PLACE(Layout, flags, 0x4);
PLACE(Layout, motion, 0x8);
PLACE(Layout, resourceId, 0xC);
PLACE(Layout, packId, 0x10);
PLACE(Layout, imageBank, 0x14);
PLACE(Layout, motionFrames, 0x18);
PLACE(Layout, parts, 0x1C);
PLACE(Layout, binds, 0x20);
PLACE(Layout, partCount, 0x24);
PLACE(Layout, step, 0x28);
PLACE(Layout, f2C, 0x2C);
PLACE(Layout, fade, 0x30);
PLACE(Layout, fadeStep, 0x34);
PLACE(Layout, pad38, 0x38);
PLACE(Layout, pos, 0x40);
PLACE(Layout, shared, 0x50);
PLACE(Layout, pad51, 0x51);
SIZE(LayoutBind, 0x8);
PLACE(LayoutBind, first, 0x0);
PLACE(LayoutBind, second, 0x2);
PLACE(LayoutBind, kind, 0x4);
SIZE(LayoutCamera, 0x20);
PLACE(LayoutCamera, scale, 0x0);
PLACE(LayoutCamera, pad4, 0x4);
PLACE(LayoutCamera, pos, 0x10);
SIZE(LayoutColor, 0x4);
PLACE(LayoutColor, word, 0x0);
PLACE(LayoutColor, rgba, 0x0);
SIZE(LayoutPart, 0x30);
PLACE(LayoutPart, x, 0x0);
PLACE(LayoutPart, y, 0x4);
PLACE(LayoutPart, z, 0x8);
PLACE(LayoutPart, padC, 0xC);
PLACE(LayoutPart, image, 0x10);
PLACE(LayoutPart, startColor, 0x14);
PLACE(LayoutPart, color, 0x18);
PLACE(LayoutPart, targetColor, 0x1C);
PLACE(LayoutPart, flags, 0x20);
PLACE(LayoutPart, f24, 0x24);
PLACE(LayoutPart, alphaStep, 0x28);
PLACE(LayoutPart, maxAlpha, 0x2C);
PLACE(LayoutPart, minAlpha, 0x2D);
PLACE(LayoutPart, pad2E, 0x2E);
SIZE(LayoutRes, 0x18);
PLACE(LayoutRes, id, 0x0);
PLACE(LayoutRes, count, 0x4);
PLACE(LayoutRes, used, 0x8);
PLACE(LayoutRes, scripts, 0xC);
PLACE(LayoutRes, f10, 0x10);
PLACE(LayoutRes, vars, 0x14);
SIZE(LayoutResEntry, 0x18);
PLACE(LayoutResEntry, id, 0x0);
PLACE(LayoutResEntry, count, 0x4);
PLACE(LayoutResEntry, used, 0x8);
PLACE(LayoutResEntry, scripts, 0xC);
PLACE(LayoutResEntry, partNames, 0x10);
PLACE(LayoutResEntry, vars, 0x14);
SIZE(LensFlareQuad, 0x50);
PLACE(LensFlareQuad, v, 0x0);
SIZE(LightBox, 0x50);
PLACE(LightBox, type, 0x0);
PLACE(LightBox, color, 0x4);
PLACE(LightBox, pad8, 0x8);
PLACE(LightBox, lo, 0x10);
PLACE(LightBox, hi, 0x20);
PLACE(LightBox, position, 0x30);
PLACE(LightBox, yaw, 0x40);
SIZE(LightBoxList, 0x60);
PLACE(LightBoxList, count, 0x0);
PLACE(LightBoxList, pad4, 0x4);
PLACE(LightBoxList, boxes, 0x10);
SIZE(ListCursor, 0xC);
PLACE(ListCursor, index, 0x0);
PLACE(ListCursor, row, 0x4);
PLACE(ListCursor, repeat, 0x8);
PLACE(ListCursor, pad9, 0x9);
SIZE(ListHead, 0x4);
PLACE(ListHead, head, 0x0);
SIZE(ListLink, 0x8);
PLACE(ListLink, prev, 0x0);
PLACE(ListLink, next, 0x4);
SIZE(ListNode, 0x8);
PLACE(ListNode, next, 0x0);
PLACE(ListNode, prev, 0x4);
SIZE(LoadScreen, 0x54);
PLACE(LoadScreen, pad0, 0x0);
PLACE(LoadScreen, done, 0x34);
PLACE(LoadScreen, pad35, 0x35);
PLACE(LoadScreen, vtable, 0x44);
PLACE(LoadScreen, mob, 0x48);
PLACE(LoadScreen, flags, 0x4C);
PLACE(LoadScreen, ticks, 0x50);
SIZE(LoadWait, 0x48);
PLACE(LoadWait, pad0, 0x0);
PLACE(LoadWait, done, 0x34);
PLACE(LoadWait, pad35, 0x35);
PLACE(LoadWait, vtable, 0x44);
SIZE(Logo, 0xC0);
PLACE(Logo, pad0, 0x0);
PLACE(Logo, done, 0x34);
PLACE(Logo, pad35, 0x35);
PLACE(Logo, vtable, 0x44);
PLACE(Logo, pad48, 0x48);
PLACE(Logo, surface, 0x50);
PLACE(Logo, step, 0xA0);
PLACE(Logo, flags, 0xA4);
PLACE(Logo, timer, 0xA8);
PLACE(Logo, fadeTime, 0xAC);
PLACE(Logo, fadeLength, 0xB0);
PLACE(Logo, fadeFrom, 0xB4);
PLACE(Logo, fadeTo, 0xB8);
PLACE(Logo, index, 0xBC);
SIZE(LookPose, 0x190);
PLACE(LookPose, current, 0x0);
PLACE(LookPose, base, 0xC0);
PLACE(LookPose, id, 0x180);
PLACE(LookPose, active, 0x184);
PLACE(LookPose, pad185, 0x185);
SIZE(MainMenu, 0x4E0);
PLACE(MainMenu, pad0, 0x0);
PLACE(MainMenu, mainLayout, 0x120);
PLACE(MainMenu, textLayout, 0x180);
PLACE(MainMenu, slashes, 0x1E0);
PLACE(MainMenu, partnerImage, 0x2D0);
PLACE(MainMenu, playerImage, 0x320);
PLACE(MainMenu, sgImage, 0x370);
PLACE(MainMenu, gauges, 0x3C0);
PLACE(MainMenu, text, 0x480);
PLACE(MainMenu, selection, 0x48C);
PLACE(MainMenu, f490, 0x490);
PLACE(MainMenu, moveDir, 0x494);
PLACE(MainMenu, f498, 0x498);
PLACE(MainMenu, equipRequested, 0x49C);
PLACE(MainMenu, pad49D, 0x49D);
PLACE(MainMenu, itemPage, 0x4A0);
PLACE(MainMenu, savePage, 0x4A4);
PLACE(MainMenu, statusPage, 0x4AC);
PLACE(MainMenu, equipPage, 0x4B0);
PLACE(MainMenu, sgPage, 0x4B1);
PLACE(MainMenu, pad4B2, 0x4B2);
PLACE(MainMenu, state, 0x4B4);
PLACE(MainMenu, params, 0x4C8);
PLACE(MainMenu, saveFinished, 0x4D0);
PLACE(MainMenu, f4D1, 0x4D1);
PLACE(MainMenu, pad4D2, 0x4D2);
SIZE(MainMenuParams, 0x8);
PLACE(MainMenuParams, page, 0x0);
PLACE(MainMenuParams, f4, 0x4);
SIZE(MasterParam, 0x16);
PLACE(MasterParam, id, 0x0);
PLACE(MasterParam, level, 0x2);
PLACE(MasterParam, baseMp, 0x4);
PLACE(MasterParam, pad6, 0x6);
PLACE(MasterParam, equips, 0xA);
PLACE(MasterParam, maxMp, 0x12);
PLACE(MasterParam, mp, 0x14);
SIZE(Mat4, 0x40);
PLACE(Mat4, m, 0x0);
SIZE(Mat44, 0x40);
PLACE(Mat44, m, 0x0);
SIZE(Mat44A, 0x40);
PLACE(Mat44A, m, 0x0);
SIZE(Mat4A, 0x40);
PLACE(Mat4A, m, 0x0);
SIZE(Mat4Axes, 0x40);
PLACE(Mat4Axes, right, 0x0);
PLACE(Mat4Axes, up, 0x10);
PLACE(Mat4Axes, forward, 0x20);
PLACE(Mat4Axes, pos, 0x30);
SIZE(Mat4Rows, 0x40);
PLACE(Mat4Rows, x, 0x0);
PLACE(Mat4Rows, y, 0x10);
PLACE(Mat4Rows, z, 0x20);
PLACE(Mat4Rows, w, 0x30);
SIZE(MaterialAnim, 0xC);
PLACE(MaterialAnim, data, 0x0);
PLACE(MaterialAnim, f4, 0x4);
PLACE(MaterialAnim, flags, 0x8);
SIZE(MaterialAnimData, 0x18);
PLACE(MaterialAnimData, trackCount, 0x0);
PLACE(MaterialAnimData, textureCount, 0x4);
PLACE(MaterialAnimData, length, 0x8);
PLACE(MaterialAnimData, flags, 0xC);
PLACE(MaterialAnimData, textures, 0x10);
PLACE(MaterialAnimData, tracks, 0x14);
SIZE(MaterialColorTween, 0x1C);
PLACE(MaterialColorTween, mode, 0x0);
PLACE(MaterialColorTween, time, 0x4);
PLACE(MaterialColorTween, duration, 0x8);
PLACE(MaterialColorTween, from, 0x10);
PLACE(MaterialColorTween, to, 0x14);
PLACE(MaterialColorTween, step, 0x18);
SIZE(MaterialKey, 0xC);
PLACE(MaterialKey, time, 0x0);
PLACE(MaterialKey, textureIndex, 0x4);
PLACE(MaterialKey, f8, 0x8);
SIZE(MaterialTrack, 0x30);
PLACE(MaterialTrack, w, 0x0);
PLACE(MaterialTrack, keyCount, 0x20);
PLACE(MaterialTrack, f24, 0x24);
PLACE(MaterialTrack, keys, 0x28);
PLACE(MaterialTrack, f2C, 0x2C);
SIZE(MaterialTween, 0xA0);
PLACE(MaterialTween, f0, 0x0);
PLACE(MaterialTween, pad4, 0x4);
PLACE(MaterialTween, uv, 0x10);
PLACE(MaterialTween, offset, 0x70);
PLACE(MaterialTween, pad78, 0x78);
PLACE(MaterialTween, color, 0x80);
PLACE(MaterialTween, pad9C, 0x9C);
SIZE(MatrixRows, 0x40);
PLACE(MatrixRows, right, 0x0);
PLACE(MatrixRows, up, 0x10);
PLACE(MatrixRows, forward, 0x20);
PLACE(MatrixRows, position, 0x30);
SIZE(MenuGroupData, 0x5EC);
PLACE(MenuGroupData, id, 0x0);
PLACE(MenuGroupData, ids, 0x4);
PLACE(MenuGroupData, pad64, 0x64);
SIZE(MenuGroups, 0x810);
PLACE(MenuGroups, enabled, 0x0);
PLACE(MenuGroups, related, 0x18);
PLACE(MenuGroups, blocked, 0x30);
PLACE(MenuGroups, f48, 0x48);
PLACE(MenuGroups, slots, 0x4C);
PLACE(MenuGroups, f8C, 0x8C);
PLACE(MenuGroups, flags, 0x90);
PLACE(MenuGroups, flagCount, 0x210);
PLACE(MenuGroups, pulse, 0x214);
PLACE(MenuGroups, pulseStep, 0x218);
PLACE(MenuGroups, selected, 0x21C);
PLACE(MenuGroups, pad222, 0x222);
PLACE(MenuGroups, data, 0x224);
SIZE(MenuIcon, 0x50);
PLACE(MenuIcon, data, 0x0);
SIZE(MeshBatch, 0x14);
PLACE(MeshBatch, count, 0x0);
PLACE(MeshBatch, type, 0x4);
PLACE(MeshBatch, format, 0x8);
PLACE(MeshBatch, parameter, 0xC);
PLACE(MeshBatch, ranges, 0x10);
SIZE(MeshGroup, 0x10);
PLACE(MeshGroup, f0, 0x0);
PLACE(MeshGroup, material, 0x4);
PLACE(MeshGroup, count, 0x8);
PLACE(MeshGroup, batches, 0xC);
SIZE(MethodValue, 0x8);
PLACE(MethodValue, offset, 0x0);
PLACE(MethodValue, func, 0x4);
SIZE(Minimap, 0x24);
PLACE(Minimap, files, 0x0);
PLACE(Minimap, grid, 0x4);
PLACE(Minimap, resources, 0x8);
PLACE(Minimap, padC, 0xC);
PLACE(Minimap, tiles, 0x14);
PLACE(Minimap, pad18, 0x18);
PLACE(Minimap, cells, 0x20);
SIZE(MinimapMark, 0x30);
PLACE(MinimapMark, kind, 0x0);
PLACE(MinimapMark, id, 0x4);
PLACE(MinimapMark, pad8, 0x8);
PLACE(MinimapMark, x, 0x10);
PLACE(MinimapMark, z, 0x14);
PLACE(MinimapMark, pad18, 0x18);
PLACE(MinimapMark, angle, 0x20);
PLACE(MinimapMark, objId, 0x24);
PLACE(MinimapMark, flagId, 0x28);
PLACE(MinimapMark, on, 0x2C);
PLACE(MinimapMark, pad2D, 0x2D);
SIZE(MinimapMarks, 0xC);
PLACE(MinimapMarks, count, 0x0);
PLACE(MinimapMarks, marks, 0x4);
PLACE(MinimapMarks, offsets, 0x8);
SIZE(Mission, 0xE0);
PLACE(Mission, pad0, 0x0);
PLACE(Mission, done, 0x34);
PLACE(Mission, pad35, 0x35);
PLACE(Mission, vtable, 0x44);
PLACE(Mission, pad48, 0x48);
PLACE(Mission, layout, 0x50);
PLACE(Mission, state, 0xB0);
PLACE(Mission, padC4, 0xC4);
PLACE(Mission, kind, 0xC8);
PLACE(Mission, fCC, 0xCC);
PLACE(Mission, finished, 0xD0);
PLACE(Mission, padD1, 0xD1);
SIZE(Mob, 0xD0);
PLACE(Mob, flags, 0x0);
PLACE(Mob, layout, 0x4);
PLACE(Mob, keys, 0x8);
PLACE(Mob, anim, 0xC);
PLACE(Mob, packIndex, 0x10);
PLACE(Mob, animIndex, 0x14);
PLACE(Mob, packCount, 0x18);
PLACE(Mob, packs, 0x1C);
PLACE(Mob, time, 0x20);
PLACE(Mob, step, 0x24);
PLACE(Mob, scale, 0x28);
PLACE(Mob, extraFromKey, 0x2C);
PLACE(Mob, extraFrames, 0x30);
PLACE(Mob, pad34, 0x34);
PLACE(Mob, matrix, 0x40);
PLACE(Mob, rootMatrix, 0x80);
PLACE(Mob, trackEnabled, 0xC0);
PLACE(Mob, padC4, 0xC4);
SIZE(MobAnim, 0x10);
PLACE(MobAnim, flags, 0x0);
PLACE(MobAnim, pad2, 0x2);
PLACE(MobAnim, trackCount, 0x4);
PLACE(MobAnim, length, 0x8);
PLACE(MobAnim, tracks, 0xC);
SIZE(MobAnimEntry, 0x8);
PLACE(MobAnimEntry, id, 0x0);
PLACE(MobAnimEntry, anim, 0x4);
SIZE(MobAnimPack, 0x10);
PLACE(MobAnimPack, p0, 0x0);
PLACE(MobAnimPack, id, 0x4);
PLACE(MobAnimPack, count, 0x8);
PLACE(MobAnimPack, items, 0xC);
SIZE(MobAnimTrack, 0x8);
PLACE(MobAnimTrack, keyCount, 0x0);
PLACE(MobAnimTrack, keys, 0x4);
SIZE(MobKey, 0x34);
PLACE(MobKey, time, 0x0);
PLACE(MobKey, x, 0x4);
PLACE(MobKey, y, 0x8);
PLACE(MobKey, scaleX, 0xC);
PLACE(MobKey, scaleY, 0x10);
PLACE(MobKey, rotX, 0x14);
PLACE(MobKey, rotY, 0x18);
PLACE(MobKey, rotZ, 0x1C);
PLACE(MobKey, drawOrder, 0x20);
PLACE(MobKey, imageIndex, 0x24);
PLACE(MobKey, color, 0x28);
PLACE(MobKey, color2, 0x2C);
PLACE(MobKey, flags, 0x30);
SIZE(MobKeyShort, 0x28);
PLACE(MobKeyShort, time, 0x0);
PLACE(MobKeyShort, pad4, 0x4);
SIZE(MobLayout, 0xE0);
PLACE(MobLayout, flags, 0x0);
PLACE(MobLayout, speed, 0x4);
PLACE(MobLayout, f8, 0x8);
PLACE(MobLayout, owner, 0xC);
PLACE(MobLayout, pad10, 0x10);
PLACE(MobLayout, vars, 0x14);
PLACE(MobLayout, pad18, 0x18);
PLACE(MobLayout, f1C, 0x1C);
PLACE(MobLayout, pad20, 0x20);
PLACE(MobLayout, keys, 0x50);
PLACE(MobLayout, pad54, 0x54);
PLACE(MobLayout, partNames, 0x64);
PLACE(MobLayout, pad68, 0x68);
PLACE(MobLayout, count, 0x84);
PLACE(MobLayout, parts, 0x88);
PLACE(MobLayout, pad8C, 0x8C);
PLACE(MobLayout, matrix, 0x90);
PLACE(MobLayout, layer, 0xD0);
PLACE(MobLayout, parentScript, 0xD4);
PLACE(MobLayout, padD8, 0xD8);
SIZE(MobPart, 0x1E0);
PLACE(MobPart, flags, 0x0);
PLACE(MobPart, frame, 0x4);
PLACE(MobPart, blend, 0x8);
PLACE(MobPart, flip, 0xC);
PLACE(MobPart, priority, 0x10);
PLACE(MobPart, parent, 0x14);
PLACE(MobPart, f18, 0x18);
PLACE(MobPart, images, 0x1C);
PLACE(MobPart, type, 0x20);
PLACE(MobPart, childOffsetY, 0x24);
PLACE(MobPart, imageIndex, 0x28);
PLACE(MobPart, drawOrder, 0x2C);
PLACE(MobPart, link, 0x30);
PLACE(MobPart, x, 0x34);
PLACE(MobPart, baseX, 0x38);
PLACE(MobPart, pad3C, 0x3C);
PLACE(MobPart, offsetX, 0x44);
PLACE(MobPart, pad48, 0x48);
PLACE(MobPart, y, 0x54);
PLACE(MobPart, baseY, 0x58);
PLACE(MobPart, pad5C, 0x5C);
PLACE(MobPart, offsetY, 0x64);
PLACE(MobPart, pad68, 0x68);
PLACE(MobPart, z, 0x74);
PLACE(MobPart, baseZ, 0x78);
PLACE(MobPart, pad7C, 0x7C);
PLACE(MobPart, scaleX, 0x94);
PLACE(MobPart, baseScaleX, 0x98);
PLACE(MobPart, pad9C, 0x9C);
PLACE(MobPart, scaleY, 0xB0);
PLACE(MobPart, baseScaleY, 0xB4);
PLACE(MobPart, padB8, 0xB8);
PLACE(MobPart, color, 0x184);
PLACE(MobPart, colorFrom, 0x188);
PLACE(MobPart, colorTo, 0x18C);
PLACE(MobPart, colorFlags, 0x190);
PLACE(MobPart, colorTime, 0x194);
PLACE(MobPart, colorDuration, 0x198);
PLACE(MobPart, pad19C, 0x19C);
PLACE(MobPart, mtx, 0x1A0);
SIZE(ModeSelect, 0x200);
PLACE(ModeSelect, pad0, 0x0);
PLACE(ModeSelect, done, 0x34);
PLACE(ModeSelect, pad35, 0x35);
PLACE(ModeSelect, vtable, 0x44);
PLACE(ModeSelect, mob, 0x48);
PLACE(ModeSelect, f4C, 0x4C);
PLACE(ModeSelect, indicator, 0x50);
PLACE(ModeSelect, text, 0xB0);
PLACE(ModeSelect, padBC, 0xBC);
PLACE(ModeSelect, dialog, 0xC0);
PLACE(ModeSelect, state, 0x1F0);
PLACE(ModeSelect, difficulty, 0x1F4);
PLACE(ModeSelect, pad1F8, 0x1F8);
SIZE(Model, 0x230);
PLACE(Model, flags, 0x0);
PLACE(Model, data, 0x4);
PLACE(Model, tagged8, 0x8);
PLACE(Model, f9, 0x9);
PLACE(Model, padA, 0xA);
PLACE(Model, position, 0x10);
PLACE(Model, rotation, 0x20);
PLACE(Model, scale, 0x30);
PLACE(Model, pad34, 0x34);
PLACE(Model, matrix, 0x40);
PLACE(Model, motion, 0x80);
PLACE(Model, nextMotion, 0x84);
PLACE(Model, motionCount, 0x88);
PLACE(Model, motions, 0x8C);
PLACE(Model, frame, 0x10C);
PLACE(Model, speed, 0x110);
PLACE(Model, rangeStart, 0x114);
PLACE(Model, rangeEnd, 0x118);
PLACE(Model, speedScale, 0x11C);
PLACE(Model, blend, 0x120);
PLACE(Model, blendStep, 0x124);
PLACE(Model, blendTime, 0x128);
PLACE(Model, nextFrame, 0x12C);
PLACE(Model, skinMatrices, 0x130);
PLACE(Model, boneMatrices, 0x134);
PLACE(Model, baseModel, 0x138);
PLACE(Model, useBoneOffsets, 0x13C);
PLACE(Model, pad13D, 0x13D);
PLACE(Model, textures, 0x140);
PLACE(Model, alpha, 0x144);
PLACE(Model, loop, 0x145);
PLACE(Model, pad146, 0x146);
PLACE(Model, uvAnim, 0x148);
PLACE(Model, uvTime, 0x14C);
PLACE(Model, uvSpeed, 0x150);
PLACE(Model, uvSpeedScale, 0x154);
PLACE(Model, pad158, 0x158);
PLACE(Model, colorAnim, 0x1A0);
PLACE(Model, colorTime, 0x1A4);
PLACE(Model, colorSpeed, 0x1A8);
PLACE(Model, colorSpeedScale, 0x1AC);
PLACE(Model, materialAnim, 0x1B0);
PLACE(Model, materialTime, 0x1B4);
PLACE(Model, materialSpeed, 0x1B8);
PLACE(Model, materialSpeedScale, 0x1BC);
PLACE(Model, motionPaused, 0x1C0);
PLACE(Model, uvPaused, 0x1C1);
PLACE(Model, colorPaused, 0x1C2);
PLACE(Model, materialPaused, 0x1C3);
PLACE(Model, rootMode, 0x1C4);
PLACE(Model, pad1C8, 0x1C8);
PLACE(Model, rootScaleX, 0x1D0);
PLACE(Model, rootScaleY, 0x1D4);
PLACE(Model, rootScaleZ, 0x1D8);
PLACE(Model, pad1DC, 0x1DC);
PLACE(Model, rotations, 0x1E4);
PLACE(Model, f1E8, 0x1E8);
PLACE(Model, shapeMotion, 0x1EC);
PLACE(Model, boneListener, 0x1F0);
PLACE(Model, bones, 0x1F4);
PLACE(Model, boneCount, 0x1F8);
PLACE(Model, boneBuffer, 0x1FC);
PLACE(Model, boneBufferSize, 0x200);
PLACE(Model, parts, 0x204);
PLACE(Model, partBuffer, 0x208);
PLACE(Model, partBufferSize, 0x20C);
PLACE(Model, materials, 0x210);
PLACE(Model, materialBuffer, 0x214);
PLACE(Model, materialBufferSize, 0x218);
PLACE(Model, fogNear, 0x21C);
PLACE(Model, fogFar, 0x220);
PLACE(Model, fogColor, 0x224);
PLACE(Model, useTaggedHeap, 0x228);
PLACE(Model, pad229, 0x229);
SIZE(ModelBone, 0xF0);
PLACE(ModelBone, name, 0x0);
PLACE(ModelBone, correction, 0x20);
PLACE(ModelBone, local, 0x60);
PLACE(ModelBone, parent, 0xA0);
PLACE(ModelBone, child, 0xA4);
PLACE(ModelBone, sibling, 0xA8);
PLACE(ModelBone, position, 0xAC);
PLACE(ModelBone, padB8, 0xB8);
PLACE(ModelBone, rotation, 0xC0);
PLACE(ModelBone, scale, 0xD0);
PLACE(ModelBone, flags, 0xDC);
PLACE(ModelBone, id, 0xE0);
PLACE(ModelBone, padE2, 0xE2);
PLACE(ModelBone, nextSibling, 0xE4);
PLACE(ModelBone, padE8, 0xE8);
SIZE(ModelBoneCmds, 0x8);
PLACE(ModelBoneCmds, type, 0x0);
PLACE(ModelBoneCmds, commands, 0x4);
SIZE(ModelBoneSet, 0x8);
PLACE(ModelBoneSet, count, 0x0);
PLACE(ModelBoneSet, bones, 0x4);
SIZE(ModelData, 0x54);
PLACE(ModelData, boneCount, 0x0);
PLACE(ModelData, bones, 0x4);
PLACE(ModelData, textureCount, 0x8);
PLACE(ModelData, textures, 0xC);
PLACE(ModelData, materialCount, 0x10);
PLACE(ModelData, materials, 0x14);
PLACE(ModelData, meshCount, 0x18);
PLACE(ModelData, meshes, 0x1C);
PLACE(ModelData, boundsMin, 0x20);
PLACE(ModelData, boundsMax, 0x2C);
PLACE(ModelData, center, 0x38);
PLACE(ModelData, radius, 0x44);
PLACE(ModelData, flags, 0x48);
PLACE(ModelData, drawPack, 0x4C);
PLACE(ModelData, textureResources, 0x50);
SIZE(ModelDrawPack, 0x14);
PLACE(ModelDrawPack, sets, 0x0);
PLACE(ModelDrawPack, numSets, 0x4);
PLACE(ModelDrawPack, size, 0x8);
PLACE(ModelDrawPack, prims, 0xC);
PLACE(ModelDrawPack, mats, 0x10);
SIZE(ModelMatCmdList, 0x8);
PLACE(ModelMatCmdList, cmds, 0x0);
PLACE(ModelMatCmdList, f4, 0x4);
SIZE(ModelMaterial, 0x3C);
PLACE(ModelMaterial, name, 0x0);
PLACE(ModelMaterial, diffuse, 0x20);
PLACE(ModelMaterial, specular, 0x24);
PLACE(ModelMaterial, pad28, 0x28);
PLACE(ModelMaterial, texture, 0x2C);
PLACE(ModelMaterial, flags, 0x30);
PLACE(ModelMaterial, pad34, 0x34);
SIZE(ModelMaterialCmds, 0x10);
PLACE(ModelMaterialCmds, commands, 0x0);
PLACE(ModelMaterialCmds, flags, 0x4);
PLACE(ModelMaterialCmds, tween, 0x8);
PLACE(ModelMaterialCmds, alpha, 0xC);
PLACE(ModelMaterialCmds, padD, 0xD);
SIZE(ModelMesh, 0x38);
PLACE(ModelMesh, name, 0x0);
PLACE(ModelMesh, count, 0x20);
PLACE(ModelMesh, bone, 0x24);
PLACE(ModelMesh, groups, 0x28);
PLACE(ModelMesh, flags, 0x2C);
PLACE(ModelMesh, pad30, 0x30);
SIZE(ModelPartCmds, 0x10);
PLACE(ModelPartCmds, commands, 0x0);
PLACE(ModelPartCmds, end, 0x4);
PLACE(ModelPartCmds, flags, 0x8);
PLACE(ModelPartCmds, tweens, 0xC);
SIZE(ModelTexture, 0x30);
PLACE(ModelTexture, name, 0x0);
PLACE(ModelTexture, texture, 0x20);
PLACE(ModelTexture, pad24, 0x24);
SIZE(Motion, 0x8);
PLACE(Motion, data, 0x0);
PLACE(Motion, id, 0x4);
SIZE(MotionAxis, 0x30);
PLACE(MotionAxis, origin, 0x0);
PLACE(MotionAxis, current, 0x4);
PLACE(MotionAxis, f8, 0x8);
PLACE(MotionAxis, goal, 0xC);
PLACE(MotionAxis, duration, 0x10);
PLACE(MotionAxis, elapsed, 0x14);
PLACE(MotionAxis, start, 0x18);
PLACE(MotionAxis, target, 0x1C);
PLACE(MotionAxis, base, 0x20);
PLACE(MotionAxis, ease, 0x24);
PLACE(MotionAxis, yawDir, 0x28);
PLACE(MotionAxis, pitchDir, 0x2C);
SIZE(MotionData, 0x18);
PLACE(MotionData, frames, 0x0);
PLACE(MotionData, partCount, 0x4);
PLACE(MotionData, step, 0x8);
PLACE(MotionData, parts, 0xC);
PLACE(MotionData, flags, 0x10);
PLACE(MotionData, length, 0x14);
SIZE(MotionKeys, 0x8);
PLACE(MotionKeys, keys, 0x0);
PLACE(MotionKeys, count, 0x4);
SIZE(MotionPak, 0x10);
PLACE(MotionPak, file, 0x0);
PLACE(MotionPak, motions, 0x4);
PLACE(MotionPak, count, 0x8);
PLACE(MotionPak, refCount, 0xC);
SIZE(MotionPart, 0x50);
PLACE(MotionPart, pad00, 0x0);
PLACE(MotionPart, id, 0x28);
PLACE(MotionPart, pad2A, 0x2A);
PLACE(MotionPart, positions, 0x40);
PLACE(MotionPart, rotations, 0x44);
PLACE(MotionPart, scales, 0x48);
PLACE(MotionPart, d, 0x4C);
SIZE(MotionSet, 0x14);
PLACE(MotionSet, flags, 0x0);
PLACE(MotionSet, count, 0x4);
PLACE(MotionSet, paks, 0x8);
PLACE(MotionSet, uvAnims, 0xC);
PLACE(MotionSet, model, 0x10);
SIZE(MovieAu, 0x8);
PLACE(MovieAu, f0, 0x0);
PLACE(MovieAu, pts, 0x4);
SIZE(MovieAudio, 0x28);
PLACE(MovieAudio, sema, 0x0);
PLACE(MovieAudio, buffers, 0x4);
PLACE(MovieAudio, times, 0x8);
PLACE(MovieAudio, writeIndex, 0xC);
PLACE(MovieAudio, readIndex, 0x10);
PLACE(MovieAudio, filledCount, 0x14);
PLACE(MovieAudio, bufferCount, 0x18);
PLACE(MovieAudio, bufferSize, 0x1C);
PLACE(MovieAudio, sync, 0x20);
PLACE(MovieAudio, lastTime, 0x24);
SIZE(MovieFlags, 0x8);
PLACE(MovieFlags, mutex, 0x0);
PLACE(MovieFlags, flags, 0x4);
SIZE(MoviePlayback, 0x8);
PLACE(MoviePlayback, skipping, 0x0);
PLACE(MoviePlayback, pad1, 0x1);
PLACE(MoviePlayback, fadeFrame, 0x4);
SIZE(MovieRing, 0x10);
PLACE(MovieRing, streamSize, 0x0);
PLACE(MovieRing, state, 0x4);
PLACE(MovieRing, ring, 0x8);
PLACE(MovieRing, sync, 0xC);
SIZE(MovieStreamPair, 0x10);
PLACE(MovieStreamPair, videoStream, 0x0);
PLACE(MovieStreamPair, videoAu, 0x4);
PLACE(MovieStreamPair, audioStream, 0x8);
PLACE(MovieStreamPair, audioAu, 0xC);
SIZE(MovieSync, 0x8);
PLACE(MovieSync, eventFlag, 0x0);
PLACE(MovieSync, flags, 0x4);
SIZE(MovieTime, 0x20);
PLACE(MovieTime, video, 0x0);
PLACE(MovieTime, audio, 0x4);
PLACE(MovieTime, buffer, 0x8);
PLACE(MovieTime, writeIndex, 0xC);
PLACE(MovieTime, readIndex, 0x10);
PLACE(MovieTime, count, 0x14);
PLACE(MovieTime, capacity, 0x18);
PLACE(MovieTime, time, 0x1C);
SIZE(MovieVideo, 0x40);
PLACE(MovieVideo, sema, 0x0);
PLACE(MovieVideo, event, 0x4);
PLACE(MovieVideo, frames, 0x8);
PLACE(MovieVideo, frameBuffer, 0xC);
PLACE(MovieVideo, times, 0x10);
PLACE(MovieVideo, writeIndex, 0x14);
PLACE(MovieVideo, readIndex, 0x18);
PLACE(MovieVideo, queued, 0x1C);
PLACE(MovieVideo, frameCount, 0x20);
PLACE(MovieVideo, pixelFormat, 0x24);
PLACE(MovieVideo, mode, 0x28);
PLACE(MovieVideo, scale, 0x2C);
PLACE(MovieVideo, width, 0x30);
PLACE(MovieVideo, height, 0x34);
PLACE(MovieVideo, mpeg, 0x38);
PLACE(MovieVideo, sync, 0x3C);
SIZE(MsgDialog, 0x2CC);
PLACE(MsgDialog, active, 0x0);
PLACE(MsgDialog, finished, 0x1);
PLACE(MsgDialog, pad2, 0x2);
PLACE(MsgDialog, params, 0x4);
PLACE(MsgDialog, pressedButton, 0x244);
PLACE(MsgDialog, pad248, 0x248);
PLACE(MsgDialog, vtable, 0x2C8);
SIZE(MsgDialogInfo, 0x29C);
PLACE(MsgDialogInfo, hasMessage, 0x0);
PLACE(MsgDialogInfo, error, 0x4);
PLACE(MsgDialogInfo, message, 0x8);
PLACE(MsgDialogInfo, isNormal, 0x208);
PLACE(MsgDialogInfo, hasSound, 0x20C);
PLACE(MsgDialogInfo, pad20D, 0x20D);
PLACE(MsgDialogInfo, buttonType, 0x210);
PLACE(MsgDialogInfo, canCancel, 0x214);
PLACE(MsgDialogInfo, pad215, 0x215);
PLACE(MsgDialogInfo, defaultButton, 0x218);
PLACE(MsgDialogInfo, left, 0x21C);
PLACE(MsgDialogInfo, right, 0x25C);
SIZE(MsgDialogParam, 0x2C4);
PLACE(MsgDialogParam, size, 0x0);
PLACE(MsgDialogParam, pad4, 0x4);
PLACE(MsgDialogParam, mode, 0x34);
PLACE(MsgDialogParam, err, 0x38);
PLACE(MsgDialogParam, msg, 0x3C);
PLACE(MsgDialogParam, flags, 0x23C);
PLACE(MsgDialogParam, pressedButton, 0x240);
PLACE(MsgDialogParam, left, 0x244);
PLACE(MsgDialogParam, right, 0x284);
SIZE(MsgDialogTask, 0x318);
PLACE(MsgDialogTask, pad0, 0x0);
PLACE(MsgDialogTask, vtable, 0x44);
PLACE(MsgDialogTask, dialog, 0x48);
PLACE(MsgDialogTask, busy, 0x314);
PLACE(MsgDialogTask, pad315, 0x315);
SIZE(MyRoom, 0x5F0);
PLACE(MyRoom, pad0, 0x0);
PLACE(MyRoom, phase, 0x10);
PLACE(MyRoom, pad14, 0x14);
PLACE(MyRoom, done, 0x34);
PLACE(MyRoom, pad35, 0x35);
PLACE(MyRoom, vtable, 0x44);
PLACE(MyRoom, pad48, 0x48);
PLACE(MyRoom, background, 0x50);
PLACE(MyRoom, main, 0xB0);
PLACE(MyRoom, state, 0x110);
PLACE(MyRoom, param, 0x124);
PLACE(MyRoom, popup, 0x140);
PLACE(MyRoom, file, 0x1A0);
PLACE(MyRoom, view, 0x1AC);
PLACE(MyRoom, mode, 0x1B0);
PLACE(MyRoom, page, 0x1B4);
PLACE(MyRoom, pendingResult, 0x1B8);
PLACE(MyRoom, result, 0x1BC);
PLACE(MyRoom, topItems, 0x1C0);
PLACE(MyRoom, topCount, 0x260);
PLACE(MyRoom, playerCostumes, 0x264);
PLACE(MyRoom, playerCostumeCount, 0x324);
PLACE(MyRoom, servantCostumes, 0x328);
PLACE(MyRoom, servantCostumeCount, 0x3E8);
PLACE(MyRoom, items3, 0x3EC);
PLACE(MyRoom, items3Count, 0x42C);
PLACE(MyRoom, maleItems, 0x430);
PLACE(MyRoom, maleItemCount, 0x4F0);
PLACE(MyRoom, femaleItems, 0x4F4);
PLACE(MyRoom, femaleItemCount, 0x5B4);
PLACE(MyRoom, params, 0x5B8);
PLACE(MyRoom, changed, 0x5E4);
PLACE(MyRoom, glassPickerActive, 0x5E5);
PLACE(MyRoom, legPickerActive, 0x5E6);
PLACE(MyRoom, viewerActive, 0x5E7);
PLACE(MyRoom, ready, 0x5E8);
PLACE(MyRoom, iconVisible, 0x5E9);
PLACE(MyRoom, pad5EA, 0x5EA);
SIZE(MyRoomItem, 0x20);
PLACE(MyRoomItem, name, 0x0);
PLACE(MyRoomItem, part, 0x4);
PLACE(MyRoomItem, part2, 0x8);
PLACE(MyRoomItem, part3, 0xC);
PLACE(MyRoomItem, textId, 0x10);
PLACE(MyRoomItem, helpTextId, 0x14);
PLACE(MyRoomItem, offsetY, 0x18);
PLACE(MyRoomItem, costumeId, 0x1C);
SIZE(MyRoomParam, 0x1C);
PLACE(MyRoomParam, cursor, 0x0);
PLACE(MyRoomParam, nextCursor, 0x4);
PLACE(MyRoomParam, glassColumn, 0x8);
PLACE(MyRoomParam, glassRow, 0xC);
PLACE(MyRoomParam, legColumn, 0x10);
PLACE(MyRoomParam, legRow, 0x14);
PLACE(MyRoomParam, finished, 0x18);
SIZE(MyRoomPartNames, 0xC);
PLACE(MyRoomPartNames, part, 0x0);
PLACE(MyRoomPartNames, part2, 0x4);
PLACE(MyRoomPartNames, part3, 0x8);
SIZE(NameEntry, 0x350);
PLACE(NameEntry, pad0, 0x0);
PLACE(NameEntry, done, 0x34);
PLACE(NameEntry, pad35, 0x35);
PLACE(NameEntry, vtable, 0x44);
PLACE(NameEntry, files, 0x48);
PLACE(NameEntry, kanji, 0x4C);
PLACE(NameEntry, pad54, 0x54);
PLACE(NameEntry, layout, 0x60);
PLACE(NameEntry, dialog, 0xC0);
PLACE(NameEntry, scrollBar, 0x1F0);
PLACE(NameEntry, text, 0x280);
PLACE(NameEntry, kanjiTable, 0x28C);
PLACE(NameEntry, kanjiRow, 0x298);
PLACE(NameEntry, kanjiScroll, 0x29C);
PLACE(NameEntry, kanjiKey, 0x2A0);
PLACE(NameEntry, strings, 0x2A4);
PLACE(NameEntry, state, 0x2A8);
PLACE(NameEntry, params, 0x2BC);
PLACE(NameEntry, pad2E8, 0x2E8);
PLACE(NameEntry, cursorOffset, 0x2F0);
PLACE(NameEntry, f300, 0x300);
PLACE(NameEntry, column, 0x310);
PLACE(NameEntry, tab, 0x314);
PLACE(NameEntry, prevColumn, 0x318);
PLACE(NameEntry, prevTab, 0x31C);
PLACE(NameEntry, savedColumn, 0x320);
PLACE(NameEntry, savedTab, 0x324);
PLACE(NameEntry, familyCursor, 0x328);
PLACE(NameEntry, givenCursor, 0x32C);
PLACE(NameEntry, nickCursor, 0x330);
PLACE(NameEntry, error, 0x334);
PLACE(NameEntry, lastColumn, 0x338);
PLACE(NameEntry, tableMode, 0x33C);
PLACE(NameEntry, edited, 0x340);
PLACE(NameEntry, tableOpen, 0x341);
PLACE(NameEntry, scrollLocked, 0x342);
PLACE(NameEntry, pad343, 0x343);
SIZE(NameEntryParams, 0x2C);
PLACE(NameEntryParams, index, 0x0);
PLACE(NameEntryParams, givenName, 0x4);
PLACE(NameEntryParams, familyName, 0x10);
PLACE(NameEntryParams, nickName, 0x1C);
PLACE(NameEntryParams, started, 0x28);
PLACE(NameEntryParams, finished, 0x29);
SIZE(NameRequest, 0x2C);
PLACE(NameRequest, index, 0x0);
PLACE(NameRequest, last, 0x4);
PLACE(NameRequest, first, 0x10);
PLACE(NameRequest, nick, 0x1C);
PLACE(NameRequest, x, 0x28);
PLACE(NameRequest, y, 0x29);
SIZE(NameScreen, 0x344);
PLACE(NameScreen, pad, 0x0);
PLACE(NameScreen, state, 0x2A8);
PLACE(NameScreen, request, 0x2BC);
PLACE(NameScreen, gap2E8, 0x2E8);
PLACE(NameScreen, first, 0x328);
PLACE(NameScreen, last, 0x32C);
PLACE(NameScreen, nick, 0x330);
PLACE(NameScreen, gap334, 0x334);
PLACE(NameScreen, nextField, 0x340);
SIZE(NamedId, 0x8);
PLACE(NamedId, name, 0x0);
PLACE(NamedId, id, 0x4);
SIZE(NavGrid, 0x20);
PLACE(NavGrid, flags, 0x0);
PLACE(NavGrid, cellCount, 0x4);
PLACE(NavGrid, width, 0x8);
PLACE(NavGrid, height, 0xC);
PLACE(NavGrid, originX, 0x10);
PLACE(NavGrid, originZ, 0x14);
PLACE(NavGrid, cells, 0x18);
PLACE(NavGrid, routes, 0x1C);
SIZE(NewSkillParams, 0x3C);
SIZE(ObjFileEntry, 0x70);
PLACE(ObjFileEntry, prev, 0x0);
PLACE(ObjFileEntry, next, 0x4);
PLACE(ObjFileEntry, flags, 0x8);
PLACE(ObjFileEntry, refs, 0xC);
PLACE(ObjFileEntry, source, 0x10);
PLACE(ObjFileEntry, info, 0x14);
PLACE(ObjFileEntry, name, 0x18);
PLACE(ObjFileEntry, packRefs, 0x58);
PLACE(ObjFileEntry, pack, 0x5C);
PLACE(ObjFileEntry, heap, 0x64);
PLACE(ObjFileEntry, newFn, 0x68);
PLACE(ObjFileEntry, freeFn, 0x6C);
SIZE(ObjFileList, 0x8);
PLACE(ObjFileList, f0, 0x0);
PLACE(ObjFileList, first, 0x4);
SIZE(ObjFilePack, 0x8);
PLACE(ObjFilePack, data, 0x0);
PLACE(ObjFilePack, count, 0x4);
SIZE(OptionConfig, 0x1C);
PLACE(OptionConfig, messageSpeed, 0x0);
PLACE(OptionConfig, voiceEnabled, 0x4);
PLACE(OptionConfig, pad5, 0x5);
PLACE(OptionConfig, bgmVolume, 0x8);
PLACE(OptionConfig, voiceVolume, 0xC);
PLACE(OptionConfig, cameraReversed, 0x10);
PLACE(OptionConfig, pad11, 0x11);
PLACE(OptionConfig, difficulty, 0x14);
PLACE(OptionConfig, useSavedData, 0x18);
SIZE(OptionMenu, 0x900);
PLACE(OptionMenu, pad0, 0x0);
PLACE(OptionMenu, done, 0x34);
PLACE(OptionMenu, pad35, 0x35);
PLACE(OptionMenu, vtable, 0x44);
PLACE(OptionMenu, pad48, 0x48);
PLACE(OptionMenu, layout, 0x50);
PLACE(OptionMenu, layoutB0, 0xB0);
PLACE(OptionMenu, surfaces110, 0x110);
PLACE(OptionMenu, surfaces430, 0x430);
PLACE(OptionMenu, surfaces750, 0x750);
PLACE(OptionMenu, indicator, 0x7F0);
PLACE(OptionMenu, text, 0x850);
PLACE(OptionMenu, state, 0x85C);
PLACE(OptionMenu, params, 0x870);
PLACE(OptionMenu, pad872, 0x872);
PLACE(OptionMenu, config, 0x874);
PLACE(OptionMenu, cursor, 0x890);
PLACE(OptionMenu, helpChars, 0x894);
PLACE(OptionMenu, speedRates, 0x898);
PLACE(OptionMenu, layer, 0x8B8);
PLACE(OptionMenu, defaults, 0x8BC);
PLACE(OptionMenu, current, 0x8D8);
PLACE(OptionMenu, pad8F4, 0x8F4);
SIZE(OptionMenuParams, 0x2);
PLACE(OptionMenuParams, started, 0x0);
PLACE(OptionMenuParams, finished, 0x1);
SIZE(Osioki, 0x940);
PLACE(Osioki, pad0, 0x0);
PLACE(Osioki, done, 0x34);
PLACE(Osioki, pad35, 0x35);
PLACE(Osioki, vtable, 0x44);
PLACE(Osioki, pad48, 0x48);
PLACE(Osioki, startLayout, 0x50);
PLACE(Osioki, selectLayout, 0xB0);
PLACE(Osioki, cursorLayout, 0x110);
PLACE(Osioki, filterLayout, 0x170);
PLACE(Osioki, charaLayout, 0x1D0);
PLACE(Osioki, sgLayout, 0x230);
PLACE(Osioki, hpLayout, 0x290);
PLACE(Osioki, text, 0x2F0);
PLACE(Osioki, state, 0x2FC);
PLACE(Osioki, params, 0x310);
PLACE(Osioki, mode, 0x31C);
PLACE(Osioki, modeStep, 0x320);
PLACE(Osioki, charaId, 0x324);
PLACE(Osioki, f328, 0x328);
PLACE(Osioki, f32C, 0x32C);
PLACE(Osioki, offset, 0x330);
PLACE(Osioki, f340, 0x340);
PLACE(Osioki, hpAnim, 0x344);
PLACE(Osioki, hp, 0x348);
PLACE(Osioki, damage, 0x34C);
PLACE(Osioki, hearts, 0x350);
PLACE(Osioki, effectPack, 0x920);
PLACE(Osioki, firstEffect, 0x924);
PLACE(Osioki, secondEffect, 0x928);
PLACE(Osioki, effect, 0x92C);
PLACE(Osioki, openedEffects, 0x930);
PLACE(Osioki, pad931, 0x931);
SIZE(OsiokiHeart, 0x1F0);
PLACE(OsiokiHeart, part, 0x0);
PLACE(OsiokiHeart, used, 0x1E0);
PLACE(OsiokiHeart, done, 0x1E1);
PLACE(OsiokiHeart, pad1E2, 0x1E2);
SIZE(OsiokiParams, 0xC);
PLACE(OsiokiParams, cursor, 0x0);
PLACE(OsiokiParams, cursorState, 0x4);
PLACE(OsiokiParams, ready, 0x8);
PLACE(OsiokiParams, f9, 0x9);
SIZE(PackFile, 0x4);
PLACE(PackFile, data, 0x0);
SIZE(Pad, 0xB4);
PLACE(Pad, f0, 0x0);
PLACE(Pad, f4, 0x4);
PLACE(Pad, btn, 0x8);
PLACE(Pad, pad68, 0x68);
PLACE(Pad, stickX, 0xA0);
PLACE(Pad, fA4, 0xA4);
PLACE(Pad, stickY, 0xA8);
PLACE(Pad, fAC, 0xAC);
PLACE(Pad, raw, 0xB0);
SIZE(PadButton, 0x8);
PLACE(PadButton, held, 0x0);
PLACE(PadButton, pressed, 0x4);
SIZE(PadRepeat, 0x8C);
PLACE(PadRepeat, enabled, 0x0);
PLACE(PadRepeat, pad1, 0x1);
PLACE(PadRepeat, held, 0x4);
PLACE(PadRepeat, masked, 0x8);
PLACE(PadRepeat, buttons, 0xC);
SIZE(PadRepeatButton, 0x8);
PLACE(PadRepeatButton, state, 0x0);
PLACE(PadRepeatButton, time, 0x4);
SIZE(Palette, 0x10);
PLACE(Palette, format, 0x0);
PLACE(Palette, count, 0x2);
PLACE(Palette, size, 0x4);
PLACE(Palette, f8, 0x8);
PLACE(Palette, colors, 0xC);
SIZE(Palette16x32, 0x40);
PLACE(Palette16x32, colors, 0x0);
SIZE(PaletteAnim, 0x420);
PLACE(PaletteAnim, colors, 0x0);
PLACE(PaletteAnim, index, 0x400);
PLACE(PaletteAnim, savedClut, 0x404);
PLACE(PaletteAnim, originalPalette, 0x408);
PLACE(PaletteAnim, texture, 0x40C);
PLACE(PaletteAnim, row, 0x410);
PLACE(PaletteAnim, start, 0x411);
PLACE(PaletteAnim, backwards, 0x412);
PLACE(PaletteAnim, count, 0x413);
PLACE(PaletteAnim, time, 0x414);
PLACE(PaletteAnim, speed, 0x418);
PLACE(PaletteAnim, pad41C, 0x41C);
SIZE(PaletteList, 0x8);
PLACE(PaletteList, entries, 0x0);
PLACE(PaletteList, count, 0x4);
SIZE(PaletteListEntry, 0x8);
PLACE(PaletteListEntry, palette, 0x0);
PLACE(PaletteListEntry, kind, 0x4);
SIZE(PartCollision, 0xC);
PLACE(PartCollision, owner, 0x0);
PLACE(PartCollision, data, 0x4);
PLACE(PartCollision, collision, 0x8);
SIZE(PartId, 0x8);
PLACE(PartId, name, 0x0);
PLACE(PartId, id, 0x4);
SIZE(Particle, 0x250);
PLACE(Particle, matrix, 0x0);
PLACE(Particle, attachMatrix, 0x40);
PLACE(Particle, quaternion, 0x80);
PLACE(Particle, origin, 0x90);
PLACE(Particle, position, 0x9C);
PLACE(Particle, previousPosition, 0xA8);
PLACE(Particle, velocity, 0xB4);
PLACE(Particle, textureAnim, 0xC0);
PLACE(Particle, texture, 0xC8);
PLACE(Particle, previousTexture, 0xCA);
PLACE(Particle, uvAnim, 0xCC);
PLACE(Particle, textureTime, 0xD4);
PLACE(Particle, textureStep, 0xD8);
PLACE(Particle, uvAnim2, 0xDC);
PLACE(Particle, distortU, 0xE4);
PLACE(Particle, distortV, 0xE8);
PLACE(Particle, scaleAnim, 0xEC);
PLACE(Particle, scale, 0x100);
PLACE(Particle, speedAnim, 0x10C);
PLACE(Particle, speed, 0x118);
PLACE(Particle, rotationAnim, 0x11C);
PLACE(Particle, rotation, 0x134);
PLACE(Particle, colorAnim, 0x140);
PLACE(Particle, lightRed, 0x150);
PLACE(Particle, lightGreen, 0x154);
PLACE(Particle, lightBlue, 0x158);
PLACE(Particle, pad15C, 0x15C);
PLACE(Particle, red, 0x160);
PLACE(Particle, green, 0x161);
PLACE(Particle, blue, 0x162);
PLACE(Particle, alpha, 0x163);
PLACE(Particle, pad164, 0x164);
PLACE(Particle, forceAnim, 0x170);
PLACE(Particle, force, 0x178);
PLACE(Particle, forceStrength, 0x184);
PLACE(Particle, forceAngle, 0x188);
PLACE(Particle, pad18C, 0x18C);
PLACE(Particle, offsetAnim, 0x190);
PLACE(Particle, offset, 0x198);
PLACE(Particle, model, 0x1A4);
PLACE(Particle, motionId, 0x1A8);
PLACE(Particle, time, 0x1AC);
PLACE(Particle, timeScale, 0x1B0);
PLACE(Particle, life, 0x1B4);
PLACE(Particle, fallSpeed, 0x1B8);
PLACE(Particle, spawnTimes, 0x1BC);
PLACE(Particle, node, 0x23E);
PLACE(Particle, next, 0x240);
PLACE(Particle, parent, 0x242);
PLACE(Particle, f244, 0x244);
PLACE(Particle, pad248, 0x248);
SIZE(ParticleList, 0xC);
PLACE(ParticleList, current, 0x0);
PLACE(ParticleList, previous, 0x2);
PLACE(ParticleList, nextIndex, 0x4);
PLACE(ParticleList, first, 0x6);
PLACE(ParticleList, next, 0x8);
PLACE(ParticleList, count, 0xA);
SIZE(ParticleNode, 0x50);
PLACE(ParticleNode, matrix, 0x0);
PLACE(ParticleNode, color, 0x40);
PLACE(ParticleNode, radius, 0x44);
PLACE(ParticleNode, pad48, 0x48);
SIZE(ParticlePool, 0x10);
PLACE(ParticlePool, items, 0x0);
PLACE(ParticlePool, capacity, 0x4);
PLACE(ParticlePool, count, 0x8);
PLACE(ParticlePool, last, 0xC);
SIZE(ParticleSpawn, 0x30);
PLACE(ParticleSpawn, emitter, 0x0);
PLACE(ParticleSpawn, origin, 0x4);
PLACE(ParticleSpawn, position, 0x10);
PLACE(ParticleSpawn, velocity, 0x1C);
PLACE(ParticleSpawn, time, 0x28);
PLACE(ParticleSpawn, parent, 0x2C);
PLACE(ParticleSpawn, index, 0x2E);
SIZE(PatternCondition, 0x20);
PLACE(PatternCondition, a, 0x0);
PLACE(PatternCondition, b, 0x4);
PLACE(PatternCondition, c, 0x8);
PLACE(PatternCondition, d, 0xC);
PLACE(PatternCondition, e, 0x10);
PLACE(PatternCondition, f, 0x14);
PLACE(PatternCondition, g, 0x18);
PLACE(PatternCondition, h, 0x1C);
SIZE(PendingEntry, 0x24);
PLACE(PendingEntry, frame, 0x0);
PLACE(PendingEntry, owner, 0x4);
PLACE(PendingEntry, sounds, 0x8);
PLACE(PendingEntry, bones, 0x10);
PLACE(PendingEntry, effects, 0x18);
PLACE(PendingEntry, extra, 0x20);
SIZE(Poem, 0x170);
PLACE(Poem, pad0, 0x0);
PLACE(Poem, done, 0x34);
PLACE(Poem, pad35, 0x35);
PLACE(Poem, vtable, 0x44);
PLACE(Poem, lightSource, 0x48);
PLACE(Poem, title, 0x50);
PLACE(Poem, poem, 0xB0);
PLACE(Poem, fade, 0x110);
PLACE(Poem, phase, 0x140);
PLACE(Poem, kind, 0x144);
PLACE(Poem, effectPacks, 0x148);
PLACE(Poem, startEffect, 0x150);
PLACE(Poem, pad154, 0x154);
PLACE(Poem, step, 0x158);
PLACE(Poem, count, 0x15C);
PLACE(Poem, voice, 0x160);
PLACE(Poem, delay, 0x164);
PLACE(Poem, finished, 0x168);
PLACE(Poem, ownsEffects, 0x169);
PLACE(Poem, pad16A, 0x16A);
SIZE(PoemLightSource, 0x8);
PLACE(PoemLightSource, vtable, 0x0);
PLACE(PoemLightSource, f4, 0x4);
SIZE(PoemTask, 0xE0);
PLACE(PoemTask, pad0, 0x0);
PLACE(PoemTask, phase, 0x10);
PLACE(PoemTask, pad14, 0x14);
PLACE(PoemTask, done, 0x34);
PLACE(PoemTask, pad35, 0x35);
PLACE(PoemTask, vtable, 0x44);
PLACE(PoemTask, lightSource, 0x48);
PLACE(PoemTask, layout, 0x50);
PLACE(PoemTask, state, 0xB0);
PLACE(PoemTask, step, 0xC0);
PLACE(PoemTask, padC4, 0xC4);
PLACE(PoemTask, fC8, 0xC8);
PLACE(PoemTask, finished, 0xCC);
PLACE(PoemTask, ownsEffects, 0xCD);
PLACE(PoemTask, padCE, 0xCE);
PLACE(PoemTask, effectPack, 0xD0);
PLACE(PoemTask, padD4, 0xD4);
SIZE(Point2, 0x8);
PLACE(Point2, x, 0x0);
PLACE(Point2, y, 0x4);
SIZE(PopupDialog, 0x130);
PLACE(PopupDialog, text, 0x0);
PLACE(PopupDialog, padC, 0xC);
PLACE(PopupDialog, layout, 0x10);
PLACE(PopupDialog, indicator, 0x70);
PLACE(PopupDialog, offset, 0xD0);
PLACE(PopupDialog, messages, 0xE0);
PLACE(PopupDialog, noPause, 0xF8);
PLACE(PopupDialog, mode, 0xFC);
PLACE(PopupDialog, state, 0x100);
PLACE(PopupDialog, choice, 0x104);
PLACE(PopupDialog, yesSound, 0x108);
PLACE(PopupDialog, noSound, 0x10C);
PLACE(PopupDialog, fade, 0x110);
PLACE(PopupDialog, layer, 0x114);
PLACE(PopupDialog, icon1, 0x118);
PLACE(PopupDialog, icon2, 0x11C);
PLACE(PopupDialog, hideDim, 0x120);
PLACE(PopupDialog, motionStarted, 0x121);
PLACE(PopupDialog, pad122, 0x122);
SIZE(Pos2, 0x10);
PLACE(Pos2, x, 0x0);
PLACE(Pos2, y, 0x4);
SIZE(Pos2W, 0x10);
PLACE(Pos2W, x, 0x0);
PLACE(Pos2W, y, 0x4);
PLACE(Pos2W, z, 0x8);
PLACE(Pos2W, w, 0xC);
SIZE(Pos3, 0x10);
PLACE(Pos3, x, 0x0);
PLACE(Pos3, y, 0x4);
PLACE(Pos3, z, 0x8);
SIZE(Pos3W, 0x10);
PLACE(Pos3W, x, 0x0);
PLACE(Pos3W, y, 0x4);
PLACE(Pos3W, z, 0x8);
PLACE(Pos3W, w, 0xC);
SIZE(PosKeyAnim, 0x14);
PLACE(PosKeyAnim, time, 0x0);
PLACE(PosKeyAnim, flags, 0x4);
PLACE(PosKeyAnim, key, 0x5);
PLACE(PosKeyAnim, pad6, 0x6);
PLACE(PosKeyAnim, position, 0x8);
SIZE(Progress, 0xD0);
PLACE(Progress, pad0, 0x0);
PLACE(Progress, done, 0x34);
PLACE(Progress, pad35, 0x35);
PLACE(Progress, vtable, 0x44);
PLACE(Progress, pad48, 0x48);
PLACE(Progress, layout, 0x50);
PLACE(Progress, state, 0xB0);
PLACE(Progress, params, 0xC4);
PLACE(Progress, padC5, 0xC5);
PLACE(Progress, kind, 0xC8);
PLACE(Progress, padCC, 0xCC);
SIZE(ProgressParams, 0x1);
PLACE(ProgressParams, finished, 0x0);
SIZE(RateKeyAnim, 0x10);
PLACE(RateKeyAnim, time, 0x0);
PLACE(RateKeyAnim, flags, 0x4);
PLACE(RateKeyAnim, key, 0x5);
PLACE(RateKeyAnim, pad6, 0x6);
PLACE(RateKeyAnim, interval, 0x8);
PLACE(RateKeyAnim, count, 0xC);
PLACE(RateKeyAnim, padE, 0xE);
SIZE(Rect, 0x10);
PLACE(Rect, x, 0x0);
PLACE(Rect, y, 0x4);
PLACE(Rect, w, 0x8);
PLACE(Rect, h, 0xC);
SIZE(Reizyu, 0xB0);
PLACE(Reizyu, pad0, 0x0);
PLACE(Reizyu, done, 0x34);
PLACE(Reizyu, pad35, 0x35);
PLACE(Reizyu, vtable, 0x44);
PLACE(Reizyu, pad48, 0x48);
PLACE(Reizyu, layout, 0x50);
SIZE(ReizyuLeo, 0xB0);
PLACE(ReizyuLeo, pad0, 0x0);
PLACE(ReizyuLeo, done, 0x34);
PLACE(ReizyuLeo, pad35, 0x35);
PLACE(ReizyuLeo, vtable, 0x44);
PLACE(ReizyuLeo, pad48, 0x48);
PLACE(ReizyuLeo, layout, 0x50);
SIZE(RenderTask, 0x1E0);
PLACE(RenderTask, flags, 0x0);
PLACE(RenderTask, frame, 0x4);
PLACE(RenderTask, blend, 0x8);
PLACE(RenderTask, flip, 0xC);
PLACE(RenderTask, priority, 0x10);
PLACE(RenderTask, parent, 0x14);
PLACE(RenderTask, f18, 0x18);
PLACE(RenderTask, data, 0x1C);
PLACE(RenderTask, type, 0x20);
PLACE(RenderTask, param, 0x24);
PLACE(RenderTask, param2, 0x28);
PLACE(RenderTask, param3, 0x2C);
PLACE(RenderTask, link, 0x30);
PLACE(RenderTask, position, 0x34);
PLACE(RenderTask, scale, 0x94);
PLACE(RenderTask, rotation, 0xE8);
PLACE(RenderTask, wave, 0x13C);
PLACE(RenderTask, color, 0x184);
PLACE(RenderTask, pad19C, 0x19C);
PLACE(RenderTask, matrix, 0x1A0);
SIZE(ResTableEntry, 0x10);
PLACE(ResTableEntry, data, 0x0);
PLACE(ResTableEntry, id, 0x4);
PLACE(ResTableEntry, count, 0x8);
PLACE(ResTableEntry, resource, 0xC);
SIZE(Rgba, 0x4);
PLACE(Rgba, r, 0x0);
PLACE(Rgba, g, 0x1);
PLACE(Rgba, b, 0x2);
PLACE(Rgba, a, 0x3);
SIZE(Rng, 0x4);
PLACE(Rng, state, 0x0);
SIZE(RotKeyAnim, 0x24);
PLACE(RotKeyAnim, time, 0x0);
PLACE(RotKeyAnim, flags, 0x4);
PLACE(RotKeyAnim, key, 0x5);
PLACE(RotKeyAnim, pad6, 0x6);
PLACE(RotKeyAnim, scale, 0x8);
PLACE(RotKeyAnim, velocity, 0xC);
PLACE(RotKeyAnim, angles, 0x18);
SIZE(Save, 0x1BA0);
PLACE(Save, playTime, 0x0);
PLACE(Save, playerId, 0x8);
PLACE(Save, playerOutfit, 0xC);
PLACE(Save, costumePart0, 0x10);
PLACE(Save, costumePart1, 0x14);
PLACE(Save, costumePart2, 0x18);
PLACE(Save, glassColor, 0x1C);
PLACE(Save, legColor, 0x1E);
PLACE(Save, accessoryFlags, 0x20);
PLACE(Save, accessoryFlags2, 0x22);
PLACE(Save, servantId, 0x24);
PLACE(Save, servantCostume, 0x28);
PLACE(Save, clearCount, 0x2C);
PLACE(Save, resumeArea, 0x30);
PLACE(Save, resumeEntryPoint, 0x34);
PLACE(Save, chosenServantId, 0x38);
PLACE(Save, chosenServantCostume, 0x3C);
PLACE(Save, config, 0x40);
PLACE(Save, startFlags, 0x5C);
PLACE(Save, checkpointRound, 0x60);
PLACE(Save, checkpointArea, 0x64);
PLACE(Save, chapter, 0x68);
PLACE(Save, f6C, 0x6C);
PLACE(Save, money, 0x70);
PLACE(Save, f74, 0x74);
PLACE(Save, battleCount, 0x78);
PLACE(Save, f7C, 0x7C);
PLACE(Save, f80, 0x80);
PLACE(Save, objective, 0x84);
PLACE(Save, familyName, 0x88);
PLACE(Save, givenName, 0x94);
PLACE(Save, nickName, 0xA0);
PLACE(Save, playerProfile, 0xAC);
PLACE(Save, padB0, 0xB0);
PLACE(Save, inv, 0xC4);
PLACE(Save, masterId, 0xCC4);
PLACE(Save, servantLevel, 0xCC6);
PLACE(Save, padCC8, 0xCC8);
PLACE(Save, paramPoints, 0xCCC);
PLACE(Save, equip0Category, 0xCCE);
PLACE(Save, equip0Id, 0xCD0);
PLACE(Save, equip1Category, 0xCD2);
PLACE(Save, equip1Id, 0xCD4);
PLACE(Save, masterMaxMp, 0xCD6);
PLACE(Save, masterMp, 0xCD8);
PLACE(Save, padCDA, 0xCDA);
PLACE(Save, totalExp, 0xCDC);
PLACE(Save, nextExp, 0xCE0);
PLACE(Save, enemyKills, 0xCE4);
PLACE(Save, padCE8, 0xCE8);
PLACE(Save, newParamPoints, 0xE9C);
PLACE(Save, resumeX, 0xEA0);
PLACE(Save, resumeY, 0xEA4);
PLACE(Save, resumeZ, 0xEA8);
PLACE(Save, resumeYaw, 0xEAC);
PLACE(Save, servantParam, 0xEB0);
PLACE(Save, servantMaxHp, 0xEF8);
PLACE(Save, servantMaxMp, 0xEFC);
PLACE(Save, servantHp, 0xF00);
PLACE(Save, servantMp, 0xF04);
PLACE(Save, padF08, 0xF08);
PLACE(Save, charaBits, 0xF1C);
SIZE(SaveCharaBits, 0xC80);
PLACE(SaveCharaBits, bits, 0x0);
PLACE(SaveCharaBits, pad500, 0x500);
SIZE(SaveConfig, 0x1C);
PLACE(SaveConfig, messageSpeed, 0x0);
PLACE(SaveConfig, voiceEnabled, 0x4);
PLACE(SaveConfig, bgmVolume, 0x8);
PLACE(SaveConfig, voiceVolume, 0xC);
PLACE(SaveConfig, cameraReversed, 0x10);
PLACE(SaveConfig, difficulty, 0x14);
PLACE(SaveConfig, useSavedData, 0x18);
SIZE(SaveDataFile, 0x10);
PLACE(SaveDataFile, buffer, 0x0);
PLACE(SaveDataFile, bufferSize, 0x4);
PLACE(SaveDataFile, size, 0x8);
PLACE(SaveDataFile, unused, 0xC);
SIZE(SaveDataParams, 0x600);
PLACE(SaveDataParams, size, 0x0);
PLACE(SaveDataParams, language, 0x4);
PLACE(SaveDataParams, buttonSwap, 0x8);
PLACE(SaveDataParams, graphicsThread, 0xC);
PLACE(SaveDataParams, accessThread, 0x10);
PLACE(SaveDataParams, fontThread, 0x14);
PLACE(SaveDataParams, soundThread, 0x18);
PLACE(SaveDataParams, result, 0x1C);
PLACE(SaveDataParams, pad20, 0x20);
PLACE(SaveDataParams, mode, 0x30);
PLACE(SaveDataParams, pad34, 0x34);
PLACE(SaveDataParams, overwriteMode, 0x38);
PLACE(SaveDataParams, gameName, 0x3C);
PLACE(SaveDataParams, saveName, 0x4C);
PLACE(SaveDataParams, saveNameList, 0x60);
PLACE(SaveDataParams, fileName, 0x64);
PLACE(SaveDataParams, dataBuf, 0x74);
PLACE(SaveDataParams, dataBufSize, 0x78);
PLACE(SaveDataParams, dataSize, 0x7C);
PLACE(SaveDataParams, title, 0x80);
PLACE(SaveDataParams, saveTitle, 0x100);
PLACE(SaveDataParams, detail, 0x180);
PLACE(SaveDataParams, parentalLevel, 0x580);
PLACE(SaveDataParams, pad581, 0x581);
PLACE(SaveDataParams, icon0, 0x584);
PLACE(SaveDataParams, icon1, 0x594);
PLACE(SaveDataParams, picture, 0x5A4);
PLACE(SaveDataParams, sound, 0x5B4);
PLACE(SaveDataParams, newData, 0x5C4);
PLACE(SaveDataParams, focus, 0x5C8);
PLACE(SaveDataParams, pad5CC, 0x5CC);
PLACE(SaveDataParams, key, 0x5DC);
PLACE(SaveDataParams, secureVersion, 0x5EC);
PLACE(SaveDataParams, pad5F0, 0x5F0);
SIZE(SaveDialog, 0x644);
PLACE(SaveDialog, info, 0x0);
PLACE(SaveDialog, mode, 0x4);
PLACE(SaveDialog, active, 0x8);
PLACE(SaveDialog, done, 0x9);
PLACE(SaveDialog, padA, 0xA);
PLACE(SaveDialog, params, 0xC);
PLACE(SaveDialog, padD, 0xD);
PLACE(SaveDialog, result, 0x28);
PLACE(SaveDialog, pad2C, 0x2C);
PLACE(SaveDialog, cancelResult, 0x5D8);
PLACE(SaveDialog, pad5DC, 0x5DC);
PLACE(SaveDialog, icon0Buffer, 0x60C);
PLACE(SaveDialog, icon0Size, 0x610);
PLACE(SaveDialog, icon1Buffer, 0x614);
PLACE(SaveDialog, icon1Size, 0x618);
PLACE(SaveDialog, pictureBuffer, 0x61C);
PLACE(SaveDialog, pictureSize, 0x620);
PLACE(SaveDialog, soundBuffer, 0x624);
PLACE(SaveDialog, soundSize, 0x628);
PLACE(SaveDialog, dataBuffer, 0x62C);
PLACE(SaveDialog, dataBufferSize, 0x630);
PLACE(SaveDialog, dataFileSize, 0x634);
PLACE(SaveDialog, pad638, 0x638);
PLACE(SaveDialog, f63C, 0x63C);
PLACE(SaveDialog, dataSize, 0x640);
SIZE(SaveDialogTask, 0x694);
PLACE(SaveDialogTask, pad0, 0x0);
PLACE(SaveDialogTask, vtable, 0x44);
PLACE(SaveDialogTask, dialog, 0x48);
PLACE(SaveDialogTask, mode, 0x68C);
PLACE(SaveDialogTask, locked, 0x690);
PLACE(SaveDialogTask, pad691, 0x691);
SIZE(SaveMenu, 0x2C0);
PLACE(SaveMenu, pad0, 0x0);
PLACE(SaveMenu, done, 0x34);
PLACE(SaveMenu, pad35, 0x35);
PLACE(SaveMenu, vtable, 0x44);
PLACE(SaveMenu, pad48, 0x48);
PLACE(SaveMenu, layout, 0x50);
PLACE(SaveMenu, indicator, 0xB0);
PLACE(SaveMenu, fade, 0x110);
PLACE(SaveMenu, text, 0x140);
PLACE(SaveMenu, state, 0x14C);
PLACE(SaveMenu, params, 0x160);
PLACE(SaveMenu, pad16C, 0x16C);
PLACE(SaveMenu, dialog, 0x170);
PLACE(SaveMenu, mode, 0x2A0);
PLACE(SaveMenu, view, 0x2A4);
PLACE(SaveMenu, entryCount, 0x2A8);
PLACE(SaveMenu, finishCallback, 0x2AC);
PLACE(SaveMenu, resumeArea, 0x2B0);
PLACE(SaveMenu, resumeEntry, 0x2B4);
PLACE(SaveMenu, finished, 0x2B8);
PLACE(SaveMenu, resetsState, 0x2B9);
PLACE(SaveMenu, flagGuard, 0x2BA);
PLACE(SaveMenu, pad2BC, 0x2BC);
SIZE(SaveMenuParams, 0xC);
PLACE(SaveMenuParams, cursor, 0x0);
PLACE(SaveMenuParams, f4, 0x4);
PLACE(SaveMenuParams, initialized, 0x8);
PLACE(SaveMenuParams, f9, 0x9);
SIZE(ScaleKeyAnim, 0x20);
PLACE(ScaleKeyAnim, time, 0x0);
PLACE(ScaleKeyAnim, flags, 0x4);
PLACE(ScaleKeyAnim, key, 0x5);
PLACE(ScaleKeyAnim, pad6, 0x6);
PLACE(ScaleKeyAnim, scale, 0x8);
PLACE(ScaleKeyAnim, baseScale, 0x14);
SIZE(ScreenBreak, 0x14);
PLACE(ScreenBreak, work, 0x0);
PLACE(ScreenBreak, flags, 0x4);
PLACE(ScreenBreak, pad5, 0x5);
PLACE(ScreenBreak, texture, 0x8);
PLACE(ScreenBreak, duration, 0xC);
PLACE(ScreenBreak, holdFrames, 0xD);
PLACE(ScreenBreak, frame, 0xE);
PLACE(ScreenBreak, kind, 0xF);
PLACE(ScreenBreak, totalFrames, 0x10);
PLACE(ScreenBreak, noiseAlpha, 0x11);
SIZE(ScreenBreakQuad, 0x60);
PLACE(ScreenBreakQuad, v, 0x0);
SIZE(ScreenBreakShard, 0xC0);
PLACE(ScreenBreakShard, v, 0x0);
SIZE(ScreenBreakWork, 0xBD80);
PLACE(ScreenBreakWork, shards, 0x0);
PLACE(ScreenBreakWork, quads, 0x4EC0);
PLACE(ScreenBreakWork, matrices, 0x7E00);
PLACE(ScreenBreakWork, position, 0x9D80);
PLACE(ScreenBreakWork, velocity, 0xA368);
PLACE(ScreenBreakWork, rotation, 0xA950);
PLACE(ScreenBreakWork, spin, 0xAF38);
PLACE(ScreenBreakWork, scale, 0xB520);
PLACE(ScreenBreakWork, alpha, 0xBB08);
PLACE(ScreenBreakWork, red, 0xBB86);
PLACE(ScreenBreakWork, green, 0xBC04);
PLACE(ScreenBreakWork, blue, 0xBC82);
PLACE(ScreenBreakWork, delay, 0xBD00);
SIZE(ScreenBuffers, 0x18);
PLACE(ScreenBuffers, shownOffset, 0x0);
PLACE(ScreenBuffers, frame, 0x4);
PLACE(ScreenBuffers, work0, 0x8);
PLACE(ScreenBuffers, work1, 0xC);
PLACE(ScreenBuffers, work2, 0x10);
PLACE(ScreenBuffers, allStatus, 0x14);
SIZE(ScreenFilter, 0x38);
PLACE(ScreenFilter, enabled, 0x0);
PLACE(ScreenFilter, blend, 0x4);
PLACE(ScreenFilter, colors, 0x8);
SIZE(ScreenState, 0x14);
PLACE(ScreenState, current, 0x0);
PLACE(ScreenState, previous, 0x8);
PLACE(ScreenState, phase, 0x10);
SIZE(Script, 0xE0);
PLACE(Script, flags, 0x0);
PLACE(Script, speed, 0x4);
PLACE(Script, exitCode, 0xC);
PLACE(Script, drawCode, 0x10);
PLACE(Script, frameCode, 0x14);
PLACE(Script, depth, 0x18);
PLACE(Script, stack, 0x1C);
PLACE(Script, base, 0x44);
PLACE(Script, varCount, 0x48);
PLACE(Script, vars, 0x4C);
PLACE(Script, regs, 0x50);
PLACE(Script, wait, 0x68);
PLACE(Script, timer, 0x6C);
PLACE(Script, res, 0x70);
PLACE(Script, res2, 0x74);
PLACE(Script, subCount, 0x78);
PLACE(Script, subs, 0x7C);
PLACE(Script, file, 0x80);
PLACE(Script, taskCount, 0x84);
PLACE(Script, tasks, 0x88);
PLACE(Script, pad8C, 0x8C);
PLACE(Script, mtx, 0x90);
PLACE(Script, layer, 0xD0);
PLACE(Script, owner, 0xD4);
PLACE(Script, padD8, 0xD8);
SIZE(ScriptContext, 0xA0);
PLACE(ScriptContext, persistent, 0x0);
PLACE(ScriptContext, save, 0x4);
PLACE(ScriptContext, state, 0x8);
PLACE(ScriptContext, actor, 0xC);
PLACE(ScriptContext, target, 0x10);
PLACE(ScriptContext, leader, 0x14);
PLACE(ScriptContext, object, 0x18);
PLACE(ScriptContext, effectFlags, 0x1C);
PLACE(ScriptContext, effectPosition, 0x20);
PLACE(ScriptContext, effectRotation, 0x30);
PLACE(ScriptContext, effectMatrix, 0x40);
PLACE(ScriptContext, effectOptions, 0x80);
PLACE(ScriptContext, effectKey, 0x84);
PLACE(ScriptContext, effectTime, 0x88);
PLACE(ScriptContext, extData, 0x8C);
PLACE(ScriptContext, spawnVariant, 0x90);
PLACE(ScriptContext, eventActive, 0x94);
PLACE(ScriptContext, pad95, 0x95);
SIZE(ScriptTask, 0x140);
PLACE(ScriptTask, pad0, 0x0);
PLACE(ScriptTask, done, 0x34);
PLACE(ScriptTask, pad35, 0x35);
PLACE(ScriptTask, vtable, 0x44);
PLACE(ScriptTask, id, 0x48);
PLACE(ScriptTask, pad4C, 0x4C);
PLACE(ScriptTask, script, 0x50);
PLACE(ScriptTask, node, 0x130);
SIZE(ScriptTaskLink, 0x10);
PLACE(ScriptTaskLink, link, 0x0);
PLACE(ScriptTaskLink, task, 0x8);
PLACE(ScriptTaskLink, padC, 0xC);
SIZE(ScrollBar, 0x90);
PLACE(ScrollBar, current, 0x0);
PLACE(ScrollBar, saved, 0x40);
PLACE(ScrollBar, hasSaved, 0x80);
PLACE(ScrollBar, pad81, 0x81);
SIZE(ScrollBarState, 0x40);
PLACE(ScrollBarState, height, 0x10);
PLACE(ScrollBarState, contentHeight, 0x14);
PLACE(ScrollBarState, step, 0x18);
PLACE(ScrollBarState, ratio, 0x1C);
PLACE(ScrollBarState, maxOffset, 0x20);
PLACE(ScrollBarState, offset, 0x24);
PLACE(ScrollBarState, barColor, 0x28);
PLACE(ScrollBarState, trackColor, 0x2C);
PLACE(ScrollBarState, drawMode, 0x30);
PLACE(ScrollBarState, layer, 0x34);
PLACE(ScrollBarState, priority, 0x38);
SIZE(SeVoice, 0x2C);
PLACE(SeVoice, bank, 0x0);
PLACE(SeVoice, program, 0x4);
PLACE(SeVoice, tone, 0x8);
PLACE(SeVoice, serial, 0xC);
PLACE(SeVoice, handle, 0x10);
PLACE(SeVoice, fade, 0x14);
PLACE(SeVoice, current, 0x18);
PLACE(SeVoice, step, 0x1C);
PLACE(SeVoice, used, 0x20);
PLACE(SeVoice, pad21, 0x21);
PLACE(SeVoice, f24, 0x24);
PLACE(SeVoice, volume, 0x28);
PLACE(SeVoice, targetVolume, 0x29);
PLACE(SeVoice, startVolume, 0x2A);
PLACE(SeVoice, pad2B, 0x2B);
SIZE(SeVoices, 0x588);
PLACE(SeVoices, thread, 0x0);
PLACE(SeVoices, serial, 0x4);
PLACE(SeVoices, voices, 0x8);
SIZE(Select, 0xC0);
PLACE(Select, pad0, 0x0);
PLACE(Select, vtable, 0x44);
PLACE(Select, step, 0x48);
PLACE(Select, mob, 0x4C);
PLACE(Select, indicator, 0x50);
PLACE(Select, targetRow, 0xB0);
PLACE(Select, row, 0xB4);
PLACE(Select, previousRow, 0xB8);
PLACE(Select, padBC, 0xBC);
SIZE(SelectScreen, 0xCC8);
PLACE(SelectScreen, pad0, 0x0);
PLACE(SelectScreen, f48, 0x48);
PLACE(SelectScreen, pad4C, 0x4C);
PLACE(SelectScreen, fBC, 0xBC);
PLACE(SelectScreen, padC0, 0xC0);
PLACE(SelectScreen, fC8, 0xC8);
PLACE(SelectScreen, padCC, 0xCC);
PLACE(SelectScreen, fE8, 0xE8);
PLACE(SelectScreen, padEC, 0xEC);
PLACE(SelectScreen, layout, 0x240);
PLACE(SelectScreen, selection, 0xCC4);
SIZE(Selection, 0x4);
PLACE(Selection, current, 0x0);
SIZE(ServantParam, 0x6C);
PLACE(ServantParam, id, 0x0);
PLACE(ServantParam, baseId, 0x2);
PLACE(ServantParam, level, 0x4);
PLACE(ServantParam, baseStrength, 0x6);
PLACE(ServantParam, baseEndurance, 0x8);
PLACE(ServantParam, baseAgility, 0xA);
PLACE(ServantParam, baseMagic, 0xC);
PLACE(ServantParam, baseLuck, 0xE);
PLACE(ServantParam, baseHp, 0x10);
PLACE(ServantParam, baseMp, 0x14);
PLACE(ServantParam, strengthGrowth, 0x16);
PLACE(ServantParam, enduranceGrowth, 0x18);
PLACE(ServantParam, agilityGrowth, 0x1A);
PLACE(ServantParam, magicGrowth, 0x1C);
PLACE(ServantParam, luckGrowth, 0x1E);
PLACE(ServantParam, hpGrowth, 0x20);
PLACE(ServantParam, mpGrowth, 0x22);
PLACE(ServantParam, ailmentResist, 0x24);
PLACE(ServantParam, effectResist2, 0x26);
PLACE(ServantParam, effectResist3, 0x28);
PLACE(ServantParam, effectResist4, 0x2A);
PLACE(ServantParam, effectResist5, 0x2C);
PLACE(ServantParam, exp, 0x2E);
PLACE(ServantParam, money, 0x30);
PLACE(ServantParam, dropKind, 0x32);
PLACE(ServantParam, dropId, 0x34);
PLACE(ServantParam, pad36, 0x36);
PLACE(ServantParam, otherDropKind, 0x38);
PLACE(ServantParam, otherDropId, 0x3A);
PLACE(ServantParam, pad3C, 0x3C);
PLACE(ServantParam, rareDropRate, 0x3E);
PLACE(ServantParam, dropRate, 0x40);
PLACE(ServantParam, resourceIndex, 0x42);
PLACE(ServantParam, rewardFlags, 0x44);
PLACE(ServantParam, pad46, 0x46);
PLACE(ServantParam, maxHp, 0x48);
PLACE(ServantParam, maxMp, 0x4C);
PLACE(ServantParam, hp, 0x50);
PLACE(ServantParam, mp, 0x54);
PLACE(ServantParam, strength, 0x58);
PLACE(ServantParam, endurance, 0x5C);
PLACE(ServantParam, agility, 0x60);
PLACE(ServantParam, magic, 0x64);
PLACE(ServantParam, luck, 0x68);
PLACE(ServantParam, flags, 0x6A);
SIZE(Sg, 0x3700);
PLACE(Sg, pad0, 0x0);
PLACE(Sg, done, 0x34);
PLACE(Sg, pad35, 0x35);
PLACE(Sg, vtable, 0x44);
PLACE(Sg, pad48, 0x48);
PLACE(Sg, layout, 0x50);
PLACE(Sg, layoutB0, 0xB0);
PLACE(Sg, layout110, 0x110);
PLACE(Sg, profileLayout, 0x170);
PLACE(Sg, profileBarLayout, 0x1D0);
PLACE(Sg, state, 0x230);
PLACE(Sg, params, 0x244);
PLACE(Sg, pad25C, 0x25C);
PLACE(Sg, indicator, 0x260);
PLACE(Sg, asset, 0x2C0);
PLACE(Sg, fade, 0x2E0);
PLACE(Sg, scrollBar, 0x310);
PLACE(Sg, items, 0x3A0);
PLACE(Sg, lines, 0x820);
PLACE(Sg, texts, 0xDA0);
PLACE(Sg, list, 0x35A0);
PLACE(Sg, rings, 0x36A0);
PLACE(Sg, mode, 0x36E0);
PLACE(Sg, openMode, 0x36E4);
PLACE(Sg, openChara, 0x36E8);
PLACE(Sg, savedVoice, 0x36EC);
PLACE(Sg, profileReady, 0x36F0);
PLACE(Sg, pad36F1, 0x36F1);
SIZE(SgAsset, 0x20);
PLACE(SgAsset, pakName, 0x0);
PLACE(SgAsset, txbName, 0x4);
PLACE(SgAsset, kind, 0x8);
PLACE(SgAsset, chara, 0xC);
PLACE(SgAsset, step, 0x10);
PLACE(SgAsset, bank, 0x14);
PLACE(SgAsset, loaded, 0x18);
PLACE(SgAsset, pad19, 0x19);
SIZE(SgDir, 0x220);
PLACE(SgDir, pad0, 0x0);
PLACE(SgDir, done, 0x34);
PLACE(SgDir, pad35, 0x35);
PLACE(SgDir, vtable, 0x44);
PLACE(SgDir, pad48, 0x48);
PLACE(SgDir, layout, 0x50);
PLACE(SgDir, icons, 0xB0);
PLACE(SgDir, state, 0x1F0);
PLACE(SgDir, pad204, 0x204);
PLACE(SgDir, text, 0x208);
PLACE(SgDir, kind, 0x214);
PLACE(SgDir, pad218, 0x218);
PLACE(SgDir, finished, 0x21C);
PLACE(SgDir, pad21D, 0x21D);
SIZE(SgFiles, 0x40);
PLACE(SgFiles, general, 0x0);
PLACE(SgFiles, records, 0x8);
PLACE(SgFiles, lines, 0x10);
PLACE(SgFiles, text, 0x18);
PLACE(SgFiles, size, 0x2C);
SIZE(SgItem, 0x60);
PLACE(SgItem, pad0, 0x0);
PLACE(SgItem, f30, 0x30);
PLACE(SgItem, pad34, 0x34);
SIZE(SgLine, 0x40);
PLACE(SgLine, flag, 0x0);
PLACE(SgLine, pad4, 0x4);
SIZE(SgPack, 0x108);
PLACE(SgPack, packPath, 0x0);
PLACE(SgPack, texturePath, 0x80);
PLACE(SgPack, imageId, 0x100);
PLACE(SgPack, state, 0x104);
SIZE(SgParams, 0x18);
PLACE(SgParams, entry, 0x0);
PLACE(SgParams, menuRow, 0x4);
PLACE(SgParams, voiceRow, 0x8);
PLACE(SgParams, scroll, 0xC);
PLACE(SgParams, textPage, 0x10);
PLACE(SgParams, started, 0x14);
PLACE(SgParams, finished, 0x15);
PLACE(SgParams, f16, 0x16);
PLACE(SgParams, imageShown, 0x17);
SIZE(SgText, 0x800);
PLACE(SgText, pad0, 0x0);
PLACE(SgText, body, 0x30);
SIZE(Shadow, 0x2F0);
PLACE(Shadow, flags, 0x0);
PLACE(Shadow, model, 0x4);
PLACE(Shadow, mesh, 0x8);
PLACE(Shadow, padC, 0xC);
PLACE(Shadow, camera, 0x10);
PLACE(Shadow, copyList, 0x2E0);
PLACE(Shadow, texture, 0x2E4);
PLACE(Shadow, pad2E8, 0x2E8);
SIZE(ShapeKeyAnim, 0x20);
PLACE(ShapeKeyAnim, time, 0x0);
PLACE(ShapeKeyAnim, flags, 0x4);
PLACE(ShapeKeyAnim, key, 0x5);
PLACE(ShapeKeyAnim, pad6, 0x6);
PLACE(ShapeKeyAnim, size, 0x8);
PLACE(ShapeKeyAnim, rotation, 0x14);
SIZE(Shop, 0xDE0);
PLACE(Shop, pad0, 0x0);
PLACE(Shop, done, 0x34);
PLACE(Shop, pad35, 0x35);
PLACE(Shop, vtable, 0x44);
PLACE(Shop, mob, 0x48);
PLACE(Shop, pad4C, 0x4C);
PLACE(Shop, indicator, 0x50);
PLACE(Shop, fade, 0xB0);
PLACE(Shop, dialog, 0xE0);
PLACE(Shop, cursor, 0x210);
PLACE(Shop, cursor2, 0x21C);
PLACE(Shop, slot, 0x228);
PLACE(Shop, padSlot, 0x238);
PLACE(Shop, layout, 0x240);
PLACE(Shop, listLayout, 0x2A0);
PLACE(Shop, equipIcons, 0x300);
PLACE(Shop, equippedMarks, 0x3F0);
PLACE(Shop, countMarks, 0x490);
PLACE(Shop, listIcons, 0x6C0);
PLACE(Shop, rowBacks, 0x8F0);
PLACE(Shop, effectIcons, 0xB20);
PLACE(Shop, skillIcons, 0xBC0);
PLACE(Shop, confirmIcon, 0xC60);
PLACE(Shop, state, 0xCB0);
PLACE(Shop, params, 0xCC4);
PLACE(Shop, text, 0xD24);
PLACE(Shop, scrollBar, 0xD30);
PLACE(Shop, cursorPart, 0xDC0);
PLACE(Shop, shopkeeper, 0xDC4);
PLACE(Shop, fDC8, 0xDC8);
PLACE(Shop, helpTab, 0xDCC);
PLACE(Shop, repeatDelay, 0xDD0);
PLACE(Shop, fDD4, 0xDD4);
PLACE(Shop, fDD5, 0xDD5);
PLACE(Shop, itemListReady, 0xDD6);
PLACE(Shop, equipListReady, 0xDD7);
PLACE(Shop, confirmOpen, 0xDD8);
PLACE(Shop, limitBuzzed, 0xDD9);
PLACE(Shop, padDDA, 0xDDA);
SIZE(ShopFiles, 0x14);
PLACE(ShopFiles, text, 0x0);
PLACE(ShopFiles, stockFile, 0x8);
PLACE(ShopFiles, stock, 0xC);
PLACE(ShopFiles, stockCount, 0x10);
SIZE(ShopParams, 0x60);
PLACE(ShopParams, selling, 0x0);
PLACE(ShopParams, menuRow, 0x4);
PLACE(ShopParams, keepSelected, 0x8);
PLACE(ShopParams, equipSlot, 0xC);
PLACE(ShopParams, scroll, 0x10);
PLACE(ShopParams, row, 0x14);
PLACE(ShopParams, quantity, 0x18);
PLACE(ShopParams, itemCategory, 0x1C);
PLACE(ShopParams, itemId, 0x20);
PLACE(ShopParams, f24, 0x24);
PLACE(ShopParams, list, 0x28);
PLACE(ShopParams, f58, 0x58);
PLACE(ShopParams, closing, 0x59);
PLACE(ShopParams, choosingSlot, 0x5A);
PLACE(ShopParams, leaving, 0x5B);
PLACE(ShopParams, leavingCategory, 0x5C);
SIZE(ShopSlot, 0x10);
PLACE(ShopSlot, money, 0x0);
PLACE(ShopSlot, category, 0x4);
PLACE(ShopSlot, id, 0x8);
PLACE(ShopSlot, count, 0xC);
SIZE(ShopStock, 0x1C);
PLACE(ShopStock, category, 0x0);
PLACE(ShopStock, id, 0x4);
PLACE(ShopStock, f8, 0x8);
PLACE(ShopStock, kind, 0xC);
PLACE(ShopStock, showFlags, 0x10);
PLACE(ShopStock, hideFlags, 0x14);
PLACE(ShopStock, var, 0x18);
PLACE(ShopStock, value, 0x1A);
SIZE(ShortGauge, 0x16);
PLACE(ShortGauge, pad00, 0x0);
PLACE(ShortGauge, maximum, 0x12);
PLACE(ShortGauge, current, 0x14);
SIZE(Size2, 0x8);
PLACE(Size2, w, 0x0);
PLACE(Size2, h, 0x4);
SIZE(SkillEntry, 0xA);
PLACE(SkillEntry, id, 0x0);
PLACE(SkillEntry, requirement, 0x2);
PLACE(SkillEntry, first, 0x4);
PLACE(SkillEntry, second, 0x6);
PLACE(SkillEntry, third, 0x8);
SIZE(SkillIcon, 0xD0);
PLACE(SkillIcon, pad0, 0x0);
PLACE(SkillIcon, done, 0x34);
PLACE(SkillIcon, pad35, 0x35);
PLACE(SkillIcon, vtable, 0x44);
PLACE(SkillIcon, pad48, 0x48);
PLACE(SkillIcon, layout, 0x50);
PLACE(SkillIcon, state, 0xB0);
PLACE(SkillIcon, params, 0xC4);
PLACE(SkillIcon, flags, 0xC8);
PLACE(SkillIcon, padCC, 0xCC);
SIZE(SkillIconParams, 0x4);
PLACE(SkillIconParams, f0, 0x0);
SIZE(SkillParams, 0x3C);
PLACE(SkillParams, preview, 0x0);
PLACE(SkillParams, id, 0x4);
PLACE(SkillParams, crit, 0x8);
PLACE(SkillParams, hp, 0xC);
PLACE(SkillParams, mp, 0x10);
PLACE(SkillParams, reduction, 0x14);
PLACE(SkillParams, magicAttackMod, 0x18);
PLACE(SkillParams, magicDefenseMod, 0x1C);
PLACE(SkillParams, attackMod, 0x20);
PLACE(SkillParams, defenseMod, 0x24);
PLACE(SkillParams, critMod, 0x28);
PLACE(SkillParams, targetCritMod, 0x2C);
PLACE(SkillParams, multiplier, 0x30);
PLACE(SkillParams, damageCut, 0x34);
PLACE(SkillParams, startHp, 0x38);
SIZE(SkillTable, 0xA8);
PLACE(SkillTable, primary, 0x0);
PLACE(SkillTable, secondary, 0x64);
PLACE(SkillTable, reserved, 0xA0);
PLACE(SkillTable, special, 0xA4);
SIZE(Sound, 0x19C90);
PLACE(Sound, bankList, 0x0);
PLACE(Sound, channels, 0x4);
PLACE(Sound, fades, 0x84);
PLACE(Sound, banks, 0xA4);
PLACE(Sound, voiceIds, 0x468);
PLACE(Sound, voiceTimes, 0xD040);
PLACE(Sound, pad19C18, 0x19C18);
PLACE(Sound, listenerMatrix, 0x19C20);
PLACE(Sound, bgmVolume, 0x19C60);
PLACE(Sound, seVolume, 0x19C61);
PLACE(Sound, pad19C62, 0x19C62);
PLACE(Sound, index, 0x19C64);
PLACE(Sound, queueDelay, 0x19C68);
PLACE(Sound, queuedSe, 0x19C6C);
PLACE(Sound, queuedSingle, 0x19C70);
PLACE(Sound, pad19C71, 0x19C71);
PLACE(Sound, queuedFade, 0x19C74);
PLACE(Sound, queuedVolume, 0x19C78);
PLACE(Sound, queuedPan, 0x19C7C);
PLACE(Sound, vtable, 0x19C80);
SIZE(SoundBankEntry, 0x14);
PLACE(SoundBankEntry, f0, 0x0);
PLACE(SoundBankEntry, f4, 0x4);
PLACE(SoundBankEntry, header, 0x8);
PLACE(SoundBankEntry, body, 0xC);
PLACE(SoundBankEntry, id, 0x10);
SIZE(SoundBankList, 0x8);
PLACE(SoundBankList, count, 0x0);
PLACE(SoundBankList, items, 0x4);
SIZE(SoundBankRef, 0x4);
PLACE(SoundBankRef, id, 0x0);
SIZE(SoundEffect, 0xC);
PLACE(SoundEffect, bank, 0x0);
PLACE(SoundEffect, program, 0x4);
PLACE(SoundEffect, tone, 0x8);
SIZE(SoundFade, 0x10);
PLACE(SoundFade, mode, 0x0);
PLACE(SoundFade, value, 0x4);
PLACE(SoundFade, step, 0x8);
PLACE(SoundFade, target, 0xC);
SIZE(SpeedKeyAnim, 0x10);
PLACE(SpeedKeyAnim, time, 0x0);
PLACE(SpeedKeyAnim, flags, 0x4);
PLACE(SpeedKeyAnim, key, 0x5);
PLACE(SpeedKeyAnim, pad6, 0x6);
PLACE(SpeedKeyAnim, speed, 0x8);
PLACE(SpeedKeyAnim, baseSpeed, 0xC);
SIZE(StaffRoll, 0x150);
PLACE(StaffRoll, pad0, 0x0);
PLACE(StaffRoll, done, 0x34);
PLACE(StaffRoll, pad35, 0x35);
PLACE(StaffRoll, vtable, 0x44);
PLACE(StaffRoll, pad48, 0x48);
PLACE(StaffRoll, layout, 0x50);
PLACE(StaffRoll, layoutB0, 0xB0);
PLACE(StaffRoll, state, 0x110);
PLACE(StaffRoll, params, 0x124);
PLACE(StaffRoll, pad126, 0x126);
PLACE(StaffRoll, page, 0x128);
PLACE(StaffRoll, frame, 0x12C);
PLACE(StaffRoll, effects, 0x130);
PLACE(StaffRoll, effectCount, 0x14C);
SIZE(StaffRollParams, 0x2);
PLACE(StaffRollParams, f0, 0x0);
PLACE(StaffRollParams, finished, 0x1);
SIZE(StatusExtraPanel, 0x410);
PLACE(StatusExtraPanel, rows, 0x0);
PLACE(StatusExtraPanel, icon, 0x320);
PLACE(StatusExtraPanel, surface370, 0x370);
PLACE(StatusExtraPanel, surface3C0, 0x3C0);
SIZE(StatusMask, 0x4);
PLACE(StatusMask, bits, 0x0);
SIZE(StatusMenu, 0xFC0);
PLACE(StatusMenu, pad0, 0x0);
PLACE(StatusMenu, done, 0x34);
PLACE(StatusMenu, pad35, 0x35);
PLACE(StatusMenu, vtable, 0x44);
PLACE(StatusMenu, pad48, 0x48);
PLACE(StatusMenu, layout, 0x50);
PLACE(StatusMenu, player, 0xB0);
PLACE(StatusMenu, servant, 0x360);
PLACE(StatusMenu, extra, 0xB10);
PLACE(StatusMenu, indicator, 0xF20);
PLACE(StatusMenu, text, 0xF80);
PLACE(StatusMenu, state, 0xF8C);
PLACE(StatusMenu, params, 0xFA0);
PLACE(StatusMenu, padFA1, 0xFA1);
PLACE(StatusMenu, page, 0xFA4);
PLACE(StatusMenu, shownPage, 0xFA8);
PLACE(StatusMenu, skillsOpen, 0xFAC);
PLACE(StatusMenu, column, 0xFB0);
PLACE(StatusMenu, row, 0xFB4);
PLACE(StatusMenu, finished, 0xFB8);
PLACE(StatusMenu, padFB9, 0xFB9);
SIZE(StatusMenuParams, 0x1);
PLACE(StatusMenuParams, started, 0x0);
SIZE(StatusPlayerPanel, 0x2B0);
PLACE(StatusPlayerPanel, bars, 0x0);
PLACE(StatusPlayerPanel, slash, 0xA0);
PLACE(StatusPlayerPanel, equipIcons, 0xF0);
PLACE(StatusPlayerPanel, equippedMarks, 0x190);
PLACE(StatusPlayerPanel, hpGauge, 0x230);
PLACE(StatusPlayerPanel, mpGauge, 0x270);
SIZE(StatusServantPanel, 0x7B0);
PLACE(StatusServantPanel, frames, 0x0);
PLACE(StatusServantPanel, statIcons, 0x190);
PLACE(StatusServantPanel, ranks, 0x320);
PLACE(StatusServantPanel, bars, 0x4B0);
PLACE(StatusServantPanel, slashes, 0x640);
PLACE(StatusServantPanel, skillIcon, 0x6E0);
PLACE(StatusServantPanel, hpGauge, 0x730);
PLACE(StatusServantPanel, mpGauge, 0x770);
SIZE(StringList, 0x8);
PLACE(StringList, count, 0x0);
PLACE(StringList, entries, 0x4);
SIZE(StringListEntry, 0x44);
PLACE(StringListEntry, id, 0x0);
PLACE(StringListEntry, text, 0x4);
SIZE(SvtSelect, 0x210);
PLACE(SvtSelect, pad0, 0x0);
PLACE(SvtSelect, done, 0x34);
PLACE(SvtSelect, pad35, 0x35);
PLACE(SvtSelect, vtable, 0x44);
PLACE(SvtSelect, pad48, 0x48);
PLACE(SvtSelect, layout, 0x50);
PLACE(SvtSelect, state, 0xB0);
PLACE(SvtSelect, params, 0xC4);
PLACE(SvtSelect, text, 0xCC);
PLACE(SvtSelect, padD8, 0xD8);
PLACE(SvtSelect, dialog, 0xE0);
SIZE(SvtSelectParams, 0x8);
PLACE(SvtSelectParams, cursor, 0x0);
PLACE(SvtSelectParams, finished, 0x4);
SIZE(SystemDialog, 0x50);
PLACE(SystemDialog, pad0, 0x0);
PLACE(SystemDialog, vtable, 0x44);
PLACE(SystemDialog, saveDialog, 0x48);
PLACE(SystemDialog, msgDialog, 0x4C);
SIZE(TaskColor, 0x18);
PLACE(TaskColor, current, 0x0);
PLACE(TaskColor, from, 0x4);
PLACE(TaskColor, to, 0x8);
PLACE(TaskColor, flags, 0xC);
PLACE(TaskColor, time, 0x10);
PLACE(TaskColor, duration, 0x14);
SIZE(TaskPosTrack, 0x20);
PLACE(TaskPosTrack, current, 0x0);
PLACE(TaskPosTrack, base, 0x4);
PLACE(TaskPosTrack, from, 0x8);
PLACE(TaskPosTrack, to, 0xC);
PLACE(TaskPosTrack, offset, 0x10);
PLACE(TaskPosTrack, flags, 0x14);
PLACE(TaskPosTrack, time, 0x18);
PLACE(TaskPosTrack, duration, 0x1C);
SIZE(TaskTrack, 0x1C);
PLACE(TaskTrack, current, 0x0);
PLACE(TaskTrack, base, 0x4);
PLACE(TaskTrack, from, 0x8);
PLACE(TaskTrack, to, 0xC);
PLACE(TaskTrack, flags, 0x10);
PLACE(TaskTrack, time, 0x14);
PLACE(TaskTrack, duration, 0x18);
SIZE(TaskWave, 0x18);
PLACE(TaskWave, current, 0x0);
PLACE(TaskWave, angle, 0x4);
PLACE(TaskWave, speed, 0x8);
PLACE(TaskWave, amplitude, 0xC);
PLACE(TaskWave, damping, 0x10);
PLACE(TaskWave, flags, 0x14);
SIZE(TexBankEntry, 0x10);
PLACE(TexBankEntry, id, 0x0);
PLACE(TexBankEntry, count, 0x4);
PLACE(TexBankEntry, textures, 0x8);
PLACE(TexBankEntry, file, 0xC);
SIZE(TexColorVertex, 0x18);
PLACE(TexColorVertex, u, 0x0);
PLACE(TexColorVertex, v, 0x4);
PLACE(TexColorVertex, color, 0x8);
PLACE(TexColorVertex, x, 0xC);
PLACE(TexColorVertex, y, 0x10);
PLACE(TexColorVertex, z, 0x14);
SIZE(TexImage, 0x20);
PLACE(TexImage, format, 0x0);
PLACE(TexImage, swizzled, 0x2);
PLACE(TexImage, width, 0x4);
PLACE(TexImage, height, 0x6);
PLACE(TexImage, bufferWidth, 0x8);
PLACE(TexImage, fA, 0xA);
PLACE(TexImage, size, 0xC);
PLACE(TexImage, data, 0x10);
PLACE(TexImage, flags, 0x14);
PLACE(TexImage, palette, 0x18);
PLACE(TexImage, f1C, 0x1C);
SIZE(TexRef, 0x18);
PLACE(TexRef, flags, 0x0);
PLACE(TexRef, width, 0x4);
PLACE(TexRef, height, 0x8);
PLACE(TexRef, halfWidth, 0xC);
PLACE(TexRef, halfHeight, 0x10);
PLACE(TexRef, texture, 0x14);
SIZE(TexVertex, 0x14);
PLACE(TexVertex, u, 0x0);
PLACE(TexVertex, v, 0x4);
PLACE(TexVertex, x, 0x8);
PLACE(TexVertex, y, 0xC);
PLACE(TexVertex, z, 0x10);
SIZE(TextScroll, 0x1C);
PLACE(TextScroll, align, 0x0);
PLACE(TextScroll, fadeSpan, 0x4);
PLACE(TextScroll, charDelay, 0x8);
PLACE(TextScroll, position, 0xC);
PLACE(TextScroll, wrap, 0x10);
PLACE(TextScroll, width, 0x14);
PLACE(TextScroll, height, 0x18);
SIZE(Texture, 0x10);
PLACE(Texture, imageCount, 0x0);
PLACE(Texture, paletteCount, 0x4);
PLACE(Texture, image, 0x8);
PLACE(Texture, palette, 0xC);
SIZE(TextureKey, 0xC);
PLACE(TextureKey, frame, 0x0);
PLACE(TextureKey, jump, 0x2);
PLACE(TextureKey, flags, 0x3);
PLACE(TextureKey, tag, 0x4);
PLACE(TextureKey, texture, 0x8);
PLACE(TextureKey, previousTexture, 0xA);
SIZE(TextureKeyAnim, 0xC);
PLACE(TextureKeyAnim, time, 0x0);
PLACE(TextureKeyAnim, flags, 0x4);
PLACE(TextureKeyAnim, key, 0x5);
PLACE(TextureKeyAnim, pad6, 0x6);
PLACE(TextureKeyAnim, texture, 0x8);
PLACE(TextureKeyAnim, previousTexture, 0xA);
SIZE(TimeIcon, 0x1A0);
PLACE(TimeIcon, pad0, 0x0);
PLACE(TimeIcon, done, 0x34);
PLACE(TimeIcon, pad35, 0x35);
PLACE(TimeIcon, vtable, 0x44);
PLACE(TimeIcon, pad48, 0x48);
PLACE(TimeIcon, layout, 0x50);
PLACE(TimeIcon, digits, 0xB0);
SIZE(Title, 0xB0);
PLACE(Title, pad0, 0x0);
PLACE(Title, done, 0x34);
PLACE(Title, pad35, 0x35);
PLACE(Title, vtable, 0x44);
PLACE(Title, state, 0x48);
PLACE(Title, step, 0x4C);
PLACE(Title, installState, 0x50);
PLACE(Title, flags, 0x54);
PLACE(Title, idleTimer, 0x58);
PLACE(Title, bgm, 0x5C);
PLACE(Title, mob, 0x60);
PLACE(Title, menuMob, 0x64);
PLACE(Title, text, 0x68);
PLACE(Title, effects, 0x74);
PLACE(Title, startEffect, 0x8C);
PLACE(Title, cursor, 0x90);
PLACE(Title, stateFrame, 0x94);
PLACE(Title, fadeFrame, 0x98);
PLACE(Title, fadeFrames, 0x9C);
PLACE(Title, fadeFrom, 0xA0);
PLACE(Title, fadeTo, 0xA4);
PLACE(Title, blinkFrame, 0xA8);
PLACE(Title, effectFrame, 0xAC);
SIZE(TitleAdvice, 0x58);
PLACE(TitleAdvice, pad0, 0x0);
PLACE(TitleAdvice, done, 0x34);
PLACE(TitleAdvice, pad35, 0x35);
PLACE(TitleAdvice, vtable, 0x44);
PLACE(TitleAdvice, mob, 0x48);
PLACE(TitleAdvice, state, 0x4C);
PLACE(TitleAdvice, step, 0x50);
PLACE(TitleAdvice, stepFrames, 0x54);
SIZE(TitleScene, 0x4C);
PLACE(TitleScene, pad0, 0x0);
PLACE(TitleScene, done, 0x34);
PLACE(TitleScene, pad35, 0x35);
PLACE(TitleScene, vtable, 0x44);
PLACE(TitleScene, step, 0x48);
SIZE(Tone, 0x8);
PLACE(Tone, volL, 0x0);
PLACE(Tone, panL, 0x1);
PLACE(Tone, volR, 0x2);
PLACE(Tone, panR, 0x3);
PLACE(Tone, f4, 0x4);
SIZE(Trail, 0x1C);
PLACE(Trail, segments, 0x0);
PLACE(Trail, count, 0x4);
PLACE(Trail, length, 0x8);
PLACE(Trail, flags, 0xC);
PLACE(Trail, padD, 0xD);
PLACE(Trail, axis, 0x10);
SIZE(TrailSegment, 0x20);
PLACE(TrailSegment, a, 0x0);
PLACE(TrailSegment, b, 0xC);
PLACE(TrailSegment, length, 0x18);
PLACE(TrailSegment, active, 0x1C);
PLACE(TrailSegment, pad1D, 0x1D);
SIZE(TrailStrip, 0x214);
PLACE(TrailStrip, points, 0x0);
PLACE(TrailStrip, index, 0x200);
PLACE(TrailStrip, color, 0x204);
PLACE(TrailStrip, edgeColor, 0x208);
PLACE(TrailStrip, width, 0x20C);
PLACE(TrailStrip, count, 0x210);
SIZE(TrailVertex, 0x18);
PLACE(TrailVertex, pos, 0x0);
PLACE(TrailVertex, u, 0xC);
PLACE(TrailVertex, v, 0x10);
PLACE(TrailVertex, a, 0x14);
PLACE(TrailVertex, pad15, 0x15);
SIZE(TreasureEntry, 0x14);
PLACE(TreasureEntry, silent, 0x0);
PLACE(TreasureEntry, flagId, 0x2);
PLACE(TreasureEntry, valid, 0x4);
PLACE(TreasureEntry, itemKind, 0x8);
PLACE(TreasureEntry, itemId, 0xC);
PLACE(TreasureEntry, amount, 0x10);
SIZE(TriggerGet, 0x54);
PLACE(TriggerGet, pad0, 0x0);
PLACE(TriggerGet, done, 0x34);
PLACE(TriggerGet, pad35, 0x35);
PLACE(TriggerGet, vtable, 0x44);
PLACE(TriggerGet, mob, 0x48);
PLACE(TriggerGet, state, 0x4C);
PLACE(TriggerGet, step, 0x50);
SIZE(TriggerUse, 0x54);
PLACE(TriggerUse, pad0, 0x0);
PLACE(TriggerUse, done, 0x34);
PLACE(TriggerUse, pad35, 0x35);
PLACE(TriggerUse, vtable, 0x44);
PLACE(TriggerUse, mob, 0x48);
PLACE(TriggerUse, state, 0x4C);
PLACE(TriggerUse, step, 0x50);
SIZE(Tutorial, 0x6C);
PLACE(Tutorial, pad0, 0x0);
PLACE(Tutorial, done, 0x34);
PLACE(Tutorial, pad35, 0x35);
PLACE(Tutorial, vtable, 0x44);
PLACE(Tutorial, tutorialId, 0x48);
PLACE(Tutorial, state, 0x4C);
PLACE(Tutorial, page, 0x50);
PLACE(Tutorial, pageCount, 0x54);
PLACE(Tutorial, fadeMode, 0x58);
PLACE(Tutorial, fadeTime, 0x5C);
PLACE(Tutorial, fadeFrom, 0x60);
PLACE(Tutorial, fadeTo, 0x64);
PLACE(Tutorial, fadeColor, 0x68);
SIZE(UnitActionVoiceEvent, 0xC);
PLACE(UnitActionVoiceEvent, frame, 0x0);
PLACE(UnitActionVoiceEvent, mode, 0x4);
PLACE(UnitActionVoiceEvent, cond, 0x8);
SIZE(UnitBlinkEvent, 0xC);
PLACE(UnitBlinkEvent, frame, 0x0);
PLACE(UnitBlinkEvent, mode, 0x4);
PLACE(UnitBlinkEvent, cond, 0x8);
SIZE(UnitBloomEvent, 0x18);
PLACE(UnitBloomEvent, frame, 0x0);
PLACE(UnitBloomEvent, first, 0x4);
PLACE(UnitBloomEvent, second, 0x8);
PLACE(UnitBloomEvent, third, 0xC);
PLACE(UnitBloomEvent, fourth, 0x10);
PLACE(UnitBloomEvent, cond, 0x14);
SIZE(UnitDamageNumberEvent, 0x14);
PLACE(UnitDamageNumberEvent, frame, 0x0);
PLACE(UnitDamageNumberEvent, kind, 0x4);
PLACE(UnitDamageNumberEvent, x, 0x8);
PLACE(UnitDamageNumberEvent, y, 0xC);
PLACE(UnitDamageNumberEvent, cond, 0x10);
SIZE(UnitEffectEvent, 0x2C);
PLACE(UnitEffectEvent, frame, 0x0);
PLACE(UnitEffectEvent, id, 0x4);
PLACE(UnitEffectEvent, target, 0x8);
PLACE(UnitEffectEvent, cond, 0xC);
PLACE(UnitEffectEvent, flags, 0x10);
PLACE(UnitEffectEvent, mode, 0x14);
PLACE(UnitEffectEvent, slot, 0x18);
PLACE(UnitEffectEvent, x, 0x1C);
PLACE(UnitEffectEvent, y, 0x20);
PLACE(UnitEffectEvent, z, 0x24);
PLACE(UnitEffectEvent, kind, 0x28);
SIZE(UnitEffectHandle, 0x14);
PLACE(UnitEffectHandle, effect, 0x0);
PLACE(UnitEffectHandle, flags, 0x4);
PLACE(UnitEffectHandle, sound, 0x8);
PLACE(UnitEffectHandle, bone, 0xC);
PLACE(UnitEffectHandle, owner, 0x10);
SIZE(UnitFaceEvent, 0xC);
PLACE(UnitFaceEvent, frame, 0x0);
PLACE(UnitFaceEvent, face, 0x4);
PLACE(UnitFaceEvent, cond, 0x8);
SIZE(UnitFadeEvent, 0x10);
PLACE(UnitFadeEvent, frame, 0x0);
PLACE(UnitFadeEvent, frames, 0x4);
PLACE(UnitFadeEvent, fadesIn, 0x8);
PLACE(UnitFadeEvent, cond, 0xC);
SIZE(UnitFarEvent, 0xC);
PLACE(UnitFarEvent, frame, 0x0);
PLACE(UnitFarEvent, distance, 0x4);
PLACE(UnitFarEvent, cond, 0x8);
SIZE(UnitFieldEvent, 0xC);
PLACE(UnitFieldEvent, frame, 0x0);
PLACE(UnitFieldEvent, slot, 0x4);
PLACE(UnitFieldEvent, cond, 0x8);
SIZE(UnitFieldFadeEvent, 0x10);
PLACE(UnitFieldFadeEvent, frame, 0x0);
PLACE(UnitFieldFadeEvent, mode, 0x4);
PLACE(UnitFieldFadeEvent, unusedValue, 0x8);
PLACE(UnitFieldFadeEvent, frames, 0xC);
SIZE(UnitFovEvent, 0x10);
PLACE(UnitFovEvent, frame, 0x0);
PLACE(UnitFovEvent, fov, 0x4);
PLACE(UnitFovEvent, frames, 0x8);
PLACE(UnitFovEvent, cond, 0xC);
SIZE(UnitFreezeEvent, 0xC);
PLACE(UnitFreezeEvent, frame, 0x0);
PLACE(UnitFreezeEvent, freezeFrames, 0x4);
PLACE(UnitFreezeEvent, cond, 0x8);
SIZE(UnitHandEvent, 0x10);
PLACE(UnitHandEvent, frame, 0x0);
PLACE(UnitHandEvent, hand, 0x4);
PLACE(UnitHandEvent, pose, 0x8);
PLACE(UnitHandEvent, cond, 0xC);
SIZE(UnitHit, 0x20);
PLACE(UnitHit, damage, 0x0);
PLACE(UnitHit, action, 0x4);
PLACE(UnitHit, source, 0x8);
PLACE(UnitHit, sound, 0xC);
PLACE(UnitHit, bone, 0x10);
PLACE(UnitHit, effect, 0x14);
PLACE(UnitHit, cmdKind, 0x18);
PLACE(UnitHit, extra, 0x1C);
SIZE(UnitHoldEvent, 0x10);
PLACE(UnitHoldEvent, frame, 0x0);
PLACE(UnitHoldEvent, value, 0x4);
PLACE(UnitHoldEvent, group, 0x8);
PLACE(UnitHoldEvent, cond, 0xC);
SIZE(UnitMessage, 0x40);
PLACE(UnitMessage, frame, 0x0);
PLACE(UnitMessage, source, 0x4);
PLACE(UnitMessage, sound, 0x8);
PLACE(UnitMessage, bone, 0xC);
PLACE(UnitMessage, effect, 0x10);
PLACE(UnitMessage, addsEffect, 0x14);
PLACE(UnitMessage, action, 0x18);
PLACE(UnitMessage, position, 0x20);
PLACE(UnitMessage, applies, 0x30);
PLACE(UnitMessage, mode, 0x31);
SIZE(UnitMessageVec, 0x10);
PLACE(UnitMessageVec, x, 0x0);
PLACE(UnitMessageVec, y, 0x4);
PLACE(UnitMessageVec, z, 0x8);
SIZE(UnitMoveEvent, 0x1C);
PLACE(UnitMoveEvent, frame, 0x0);
PLACE(UnitMoveEvent, mode, 0x4);
PLACE(UnitMoveEvent, kind, 0x8);
PLACE(UnitMoveEvent, x, 0xC);
PLACE(UnitMoveEvent, y, 0x10);
PLACE(UnitMoveEvent, z, 0x14);
PLACE(UnitMoveEvent, cond, 0x18);
SIZE(UnitNearEvent, 0xC);
PLACE(UnitNearEvent, frame, 0x0);
PLACE(UnitNearEvent, distance, 0x4);
PLACE(UnitNearEvent, cond, 0x8);
SIZE(UnitPattern, 0x64);
PLACE(UnitPattern, f0, 0x0);
PLACE(UnitPattern, f4, 0x4);
PLACE(UnitPattern, f8, 0x8);
PLACE(UnitPattern, commands, 0xC);
PLACE(UnitPattern, rates, 0x24);
PLACE(UnitPattern, cond, 0x3C);
PLACE(UnitPattern, weight, 0x5C);
PLACE(UnitPattern, priority, 0x60);
SIZE(UnitPatternCondition, 0x20);
PLACE(UnitPatternCondition, a, 0x0);
PLACE(UnitPatternCondition, b, 0x4);
PLACE(UnitPatternCondition, c, 0x8);
PLACE(UnitPatternCondition, d, 0xC);
PLACE(UnitPatternCondition, e, 0x10);
PLACE(UnitPatternCondition, f, 0x14);
PLACE(UnitPatternCondition, g, 0x18);
PLACE(UnitPatternCondition, h, 0x1C);
SIZE(UnitPosition, 0x10);
PLACE(UnitPosition, x, 0x0);
PLACE(UnitPosition, y, 0x4);
PLACE(UnitPosition, z, 0x8);
SIZE(UnitPropShowEvent, 0x10);
PLACE(UnitPropShowEvent, frame, 0x0);
PLACE(UnitPropShowEvent, shows, 0x4);
PLACE(UnitPropShowEvent, group, 0x8);
PLACE(UnitPropShowEvent, cond, 0xC);
SIZE(UnitRollEvent, 0x10);
PLACE(UnitRollEvent, frame, 0x0);
PLACE(UnitRollEvent, roll, 0x4);
PLACE(UnitRollEvent, frames, 0x8);
PLACE(UnitRollEvent, cond, 0xC);
SIZE(UnitScreenFadeEvent, 0x18);
PLACE(UnitScreenFadeEvent, frame, 0x0);
PLACE(UnitScreenFadeEvent, from, 0x4);
PLACE(UnitScreenFadeEvent, to, 0x8);
PLACE(UnitScreenFadeEvent, length, 0xC);
PLACE(UnitScreenFadeEvent, mode, 0x10);
PLACE(UnitScreenFadeEvent, cond, 0x14);
SIZE(UnitShakeEvent, 0x18);
PLACE(UnitShakeEvent, frame, 0x0);
PLACE(UnitShakeEvent, mode, 0x4);
PLACE(UnitShakeEvent, duration, 0x8);
PLACE(UnitShakeEvent, strengthX, 0xC);
PLACE(UnitShakeEvent, strengthY, 0x10);
PLACE(UnitShakeEvent, cond, 0x14);
SIZE(UnitShiftEvent, 0x14);
PLACE(UnitShiftEvent, frame, 0x0);
PLACE(UnitShiftEvent, red, 0x4);
PLACE(UnitShiftEvent, green, 0x8);
PLACE(UnitShiftEvent, blue, 0xC);
PLACE(UnitShiftEvent, cond, 0x10);
SIZE(UnitShotEvent, 0x14);
PLACE(UnitShotEvent, frame, 0x0);
PLACE(UnitShotEvent, id, 0x4);
PLACE(UnitShotEvent, priority, 0x8);
PLACE(UnitShotEvent, cond, 0xC);
PLACE(UnitShotEvent, playsCamAnim, 0x10);
SIZE(UnitShowEvent, 0x10);
PLACE(UnitShowEvent, frame, 0x0);
PLACE(UnitShowEvent, shows, 0x4);
PLACE(UnitShowEvent, group, 0x8);
PLACE(UnitShowEvent, cond, 0xC);
SIZE(UnitSlowEvent, 0x10);
PLACE(UnitSlowEvent, frame, 0x0);
PLACE(UnitSlowEvent, slowFrames, 0x4);
PLACE(UnitSlowEvent, slowRate, 0x8);
PLACE(UnitSlowEvent, cond, 0xC);
SIZE(UnitTextEvent, 0x6C);
PLACE(UnitTextEvent, frame, 0x0);
PLACE(UnitTextEvent, text, 0x4);
PLACE(UnitTextEvent, frames, 0x64);
PLACE(UnitTextEvent, cond, 0x68);
SIZE(UnitWeaponEvent, 0x10);
PLACE(UnitWeaponEvent, frame, 0x0);
PLACE(UnitWeaponEvent, weapon, 0x4);
PLACE(UnitWeaponEvent, shows, 0x8);
PLACE(UnitWeaponEvent, cond, 0xC);
SIZE(UnitZoomEvent, 0x14);
PLACE(UnitZoomEvent, frame, 0x0);
PLACE(UnitZoomEvent, mode, 0x4);
PLACE(UnitZoomEvent, amount, 0x8);
PLACE(UnitZoomEvent, frames, 0xC);
PLACE(UnitZoomEvent, cond, 0x10);
SIZE(UvAnimData, 0x20);
PLACE(UvAnimData, pad0, 0x0);
PLACE(UvAnimData, flags, 0x8);
PLACE(UvAnimData, padC, 0xC);
PLACE(UvAnimData, vtable, 0x18);
PLACE(UvAnimData, data, 0x1C);
SIZE(UvAnimKey, 0x10);
PLACE(UvAnimKey, frame, 0x0);
PLACE(UvAnimKey, x, 0x4);
PLACE(UvAnimKey, y, 0x8);
PLACE(UvAnimKey, rot, 0xC);
SIZE(UvAnimPak, 0x10);
PLACE(UvAnimPak, file, 0x0);
PLACE(UvAnimPak, anims, 0x4);
PLACE(UvAnimPak, count, 0x8);
PLACE(UvAnimPak, refCount, 0xC);
SIZE(UvAnimPakEntry, 0x24);
PLACE(UvAnimPakEntry, pad0, 0x0);
PLACE(UvAnimPakEntry, data, 0x1C);
PLACE(UvAnimPakEntry, id, 0x20);
SIZE(UvAnimTrack, 0x4C);
PLACE(UvAnimTrack, pad, 0x0);
PLACE(UvAnimTrack, id, 0x40);
PLACE(UvAnimTrack, keyCount, 0x44);
PLACE(UvAnimTrack, keys, 0x48);
SIZE(UvTween, 0x60);
PLACE(UvTween, mode, 0x0);
PLACE(UvTween, time, 0x4);
PLACE(UvTween, duration, 0x8);
PLACE(UvTween, padC, 0xC);
PLACE(UvTween, current, 0x10);
PLACE(UvTween, from, 0x20);
PLACE(UvTween, to, 0x30);
PLACE(UvTween, step, 0x40);
PLACE(UvTween, angleFrom, 0x50);
PLACE(UvTween, angleTo, 0x54);
PLACE(UvTween, angleStep, 0x58);
PLACE(UvTween, angle, 0x5C);
SIZE(Vec2, 0x8);
PLACE(Vec2, x, 0x0);
PLACE(Vec2, y, 0x4);
SIZE(Vec2A, 0x10);
PLACE(Vec2A, x, 0x0);
PLACE(Vec2A, y, 0x4);
SIZE(Vec2W, 0x10);
PLACE(Vec2W, x, 0x0);
PLACE(Vec2W, y, 0x4);
PLACE(Vec2W, z, 0x8);
PLACE(Vec2W, w, 0xC);
SIZE(Vec2WA, 0x10);
PLACE(Vec2WA, x, 0x0);
PLACE(Vec2WA, y, 0x4);
PLACE(Vec2WA, z, 0x8);
PLACE(Vec2WA, w, 0xC);
SIZE(Vec2Zero, 0x10);
PLACE(Vec2Zero, x, 0x0);
PLACE(Vec2Zero, y, 0x4);
SIZE(Vec3, 0xC);
PLACE(Vec3, x, 0x0);
PLACE(Vec3, y, 0x4);
PLACE(Vec3, z, 0x8);
SIZE(Vec3A, 0x10);
PLACE(Vec3A, x, 0x0);
PLACE(Vec3A, y, 0x4);
PLACE(Vec3A, z, 0x8);
SIZE(Vec3Copy, 0x10);
PLACE(Vec3Copy, x, 0x0);
PLACE(Vec3Copy, y, 0x4);
PLACE(Vec3Copy, z, 0x8);
PLACE(Vec3Copy, w, 0xC);
SIZE(Vec3W, 0x10);
PLACE(Vec3W, x, 0x0);
PLACE(Vec3W, y, 0x4);
PLACE(Vec3W, z, 0x8);
PLACE(Vec3W, w, 0xC);
SIZE(Vec3WA, 0x10);
PLACE(Vec3WA, x, 0x0);
PLACE(Vec3WA, y, 0x4);
PLACE(Vec3WA, z, 0x8);
PLACE(Vec3WA, w, 0xC);
SIZE(Vec4, 0x10);
PLACE(Vec4, x, 0x0);
PLACE(Vec4, y, 0x4);
PLACE(Vec4, z, 0x8);
PLACE(Vec4, w, 0xC);
SIZE(Vec4A, 0x10);
PLACE(Vec4A, x, 0x0);
PLACE(Vec4A, y, 0x4);
PLACE(Vec4A, z, 0x8);
PLACE(Vec4A, w, 0xC);
SIZE(VecKey, 0x14);
PLACE(VecKey, frame, 0x0);
PLACE(VecKey, jump, 0x2);
PLACE(VecKey, curve, 0x3);
PLACE(VecKey, tag, 0x4);
PLACE(VecKey, value, 0x8);
SIZE(WideGauge, 0x58);
PLACE(WideGauge, pad00, 0x0);
PLACE(WideGauge, maximum, 0x4C);
PLACE(WideGauge, f50, 0x50);
PLACE(WideGauge, current, 0x54);
SIZE(ZoomBlur, 0x38);
PLACE(ZoomBlur, count, 0x0);
PLACE(ZoomBlur, alphaStart, 0x4);
PLACE(ZoomBlur, alphaEnd, 0x8);
PLACE(ZoomBlur, red, 0xC);
PLACE(ZoomBlur, green, 0x10);
PLACE(ZoomBlur, blue, 0x14);
PLACE(ZoomBlur, alpha, 0x18);
PLACE(ZoomBlur, startScaleX, 0x1C);
PLACE(ZoomBlur, startScaleY, 0x20);
PLACE(ZoomBlur, textureScale, 0x24);
PLACE(ZoomBlur, scaleX, 0x28);
PLACE(ZoomBlur, scaleY, 0x2C);
PLACE(ZoomBlur, offsetX, 0x30);
PLACE(ZoomBlur, offsetY, 0x34);
SIZE(bidirectional_iterator_tag, 0x1);
SIZE(forward_iterator_tag, 0x1);
SIZE(input_iterator_tag, 0x1);
