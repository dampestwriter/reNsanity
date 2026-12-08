set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION ON)

add_compile_definitions(_GNU_SOURCE)
add_compile_options(-ffp-contract=off -frounding-math)
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -fno-semantic-interposition -fomit-frame-pointer -fno-math-errno")

find_program(PS2R_UAM uam HINTS "$ENV{DEVKITPRO}/tools/bin" NO_CMAKE_FIND_ROOT_PATH REQUIRED)
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/dkgen" "${CMAKE_CURRENT_BINARY_DIR}/generated")

set(PS2R_PORTLIBS "$ENV{DEVKITPRO}/portlibs/switch")
set(PS2R_DEKO_GEN "${CMAKE_CURRENT_BINARY_DIR}/dkgen")
set(PS2R_INPUT_GEN "${CMAKE_CURRENT_BINARY_DIR}/generated")

set(ps2r_title_hle_SOURCES
    twinsanity/math/math_library.cpp
    twinsanity/math/collision_math.cpp
    twinsanity/math/culling_math.cpp
    twinsanity/math/culling_planes.cpp
    twinsanity/math/clipping_math.cpp
    twinsanity/math/joint_math.cpp
    twinsanity/math/ray_math.cpp
    twinsanity/math/particle_view_math.cpp
    twinsanity/math/decal_math.cpp
    twinsanity/graphics/rounding_guard.cpp
    twinsanity/graphics/mesh_geometry.cpp
    twinsanity/graphics/skin_geometry.cpp
    twinsanity/input/input.cpp
    twinsanity/saves/save_storage.cpp
    twinsanity/stream/files.cpp
    twinsanity/graphics/shadow_geometry.cpp
)
set(ps2r_title_vu1_library_SOURCES
    twinsanity/vu1/library_common.cpp
    twinsanity/vu1/skinned_lit_strip.cpp
    twinsanity/vu1/zero_kick.cpp
)
set(ps2r_title_audio_SOURCES
    twinsanity/audio/audio.cpp
    twinsanity/audio/sample_voice.cpp
    twinsanity/audio/volume_ramp.cpp
    twinsanity/audio/music_asset.cpp
)
set(ps2r_ps2e_draw_SOURCES
    platform/ps2e/ps2e_draw.cpp
    platform/ps2e/ps2e_draw_backend_switch.cpp
    platform/ps2e/present_pacer.cpp
    platform/ps2e/scene_interpolator.cpp
)
set(ps2r_ps2e_movie_SOURCES
    platform/ps2e/ps2e_movie.cpp
)
set(ps2r_ipu_SOURCES
    ipu/pss_demux.cpp
    ipu/fmv_audio_capture.cpp
    ipu/ffmpeg_video_decoder.cpp
    ipu/yuv_rgba.cpp
)
set(ps2r_gs_hle_texsrc_SOURCES
    gs/texsrc/clut_heal_cache.cpp
    gs/texsrc/texture_decoder.cpp
)
set(ps2r_gs_hle_targets_SOURCES
    gs/targets/vram_layout.cpp
)
set(ps2r_gs_xfer_SOURCES
    gs/xfer/transfer_engine.cpp
)
set(ps2r_gs_vram_SOURCES
    gs/vram/page_record.cpp
    gs/vram/vram_image.cpp
)
set(ps2r_render_deko_SOURCES
    render/deko/dk_device.cpp
    render/deko/dk_draw.cpp
    render/blend_ff_map.cpp
    render/cd_copy_policy.cpp
    render/draw_policy.cpp
    render/gs_specialize.cpp
    render/texture_mips.cpp
    render/vertex_convert.cpp
    "${PS2R_DEKO_GEN}/dk_shaders_gen.cpp"
)
set(ps2r_platform_sdl_SOURCES
    platform/sdl/window.cpp
    platform/sdl/audio_pull_ring.cpp
    platform/sdl/sdl_audio_sink.cpp
    platform/sdl/input/input_mapper.cpp
    platform/sdl/input/gamepad_convert.cpp
    platform/sdl/input/pad_button_map.cpp
    platform/sdl/input/keyboard_mouse_backend.cpp
    platform/sdl/input/gamepad_backend.cpp
    platform/sdl/input/input_system.cpp
)
set(ps2r_gs_ir_SOURCES
    gs/ir/gsdl_format.cpp
)
set(ps2r_gs_format_SOURCES
    gs/format/psm_layout.cpp
    gs/format/clut_layout.cpp
    gs/format/texa_expand.cpp
    gs/format/pixel_convert.cpp
    gs/format/block_decode.cpp
)
set(ps2r_cdvd_SOURCES
    cdvd/iso_fs.cpp
    cdvd/read_timing.cpp
)
set(ps2r_vu_SOURCES
    vu/vu_chop_round_guard.cpp
    vu/vu_float.cpp
)
set(ps2r_ee_SOURCES
    ee/cpu/guest_park.cpp
    ee/recomp_abi/recomp_abi.cpp
    ee/timing/tick_source.cpp
    ee/timing/emu_domain.cpp
    ee/timing/regime_detector.cpp
    ee/timing/derived_clocks.cpp
    ee/timing/tick_sync.cpp
    ee/timing/boundary_protocol.cpp
    ee/timing/field_pacer.cpp
    ee/mem/main_memory.cpp
)
set(ps2r_sound_SOURCES
    sound/vag_decoder.cpp
    sound/spu2_dsp.cpp
    sound/audio_mixer.cpp
)
set(ps2r_core_SOURCES
    core/config/config.cpp
    core/config/config_loader.cpp
    core/config/settings_file.cpp
)
set(ps2r_host_SOURCES
    platform/host/platform.cpp
    platform/host/host_posix.cpp
)

foreach(lib IN ITEMS
        ps2r_title_hle
        ps2r_title_vu1_library
        ps2r_title_audio
        ps2r_ps2e_draw
        ps2r_ps2e_movie
        ps2r_ipu
        ps2r_gs_hle_texsrc
        ps2r_gs_hle_targets
        ps2r_gs_xfer
        ps2r_gs_vram
        ps2r_render_deko
        ps2r_platform_sdl
        ps2r_gs_ir
        ps2r_gs_format
        ps2r_cdvd
        ps2r_vu
        ps2r_ee
        ps2r_sound
        ps2r_core
        ps2r_host
    )
    add_library(${lib} STATIC ${${lib}_SOURCES})
    target_include_directories(${lib} PUBLIC "${CMAKE_SOURCE_DIR}")
    target_compile_options(${lib} PRIVATE -Wall -Wextra -Werror)
endforeach()

set_source_files_properties(
    twinsanity/math/culling_math.cpp
    twinsanity/math/culling_planes.cpp
    twinsanity/math/clipping_math.cpp
    twinsanity/math/joint_math.cpp
    twinsanity/math/ray_math.cpp
    twinsanity/math/particle_view_math.cpp
    twinsanity/math/decal_math.cpp
    twinsanity/graphics/mesh_geometry.cpp
    twinsanity/graphics/skin_geometry.cpp
    twinsanity/graphics/shadow_geometry.cpp
    PROPERTIES COMPILE_OPTIONS "-ffp-contract=off")

foreach(lib IN ITEMS ps2r_vu ps2r_title_vu1_library)
    target_compile_options(${lib} PRIVATE -O2 -fno-strict-aliasing -fwrapv)
    set_target_properties(${lib} PROPERTIES INTERPROCEDURAL_OPTIMIZATION OFF)
endforeach()

foreach(lib IN ITEMS ps2r_ipu ps2r_render_deko)
    target_include_directories(${lib} SYSTEM PRIVATE "${PS2R_PORTLIBS}/include")
endforeach()
target_include_directories(ps2r_ps2e_draw SYSTEM PRIVATE "${PS2R_PORTLIBS}/include" "${PS2R_PORTLIBS}/include/SDL2")
target_include_directories(ps2r_platform_sdl SYSTEM PRIVATE "${PS2R_PORTLIBS}/include/SDL2" "${PS2R_PORTLIBS}/include")

file(READ "${CMAKE_CURRENT_SOURCE_DIR}/platform/sdl/input/default_bindings.ini" _ps2r_input_ini)
file(WRITE "${PS2R_INPUT_GEN}/input_default_bindings.h"
"namespace ps2r::platform::sdl {
inline const char* const kDefaultBindingsIni = R\"PS2INI(${_ps2r_input_ini})PS2INI\";
}
")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/platform/sdl/input/default_bindings.ini")
target_include_directories(ps2r_platform_sdl PRIVATE "${PS2R_INPUT_GEN}")

set(PS2R_DEKO_DIR "${CMAKE_CURRENT_SOURCE_DIR}/render/deko")
add_custom_command(
    OUTPUT "${PS2R_DEKO_GEN}/dk_shaders_gen.cpp" "${PS2R_DEKO_GEN}/dk_shaders_gen.h"
    COMMAND ${Python3_EXECUTABLE} "${PS2R_DEKO_DIR}/dk_shadergen.py"
            "${PS2R_DEKO_DIR}/dk_shader_sources.glsl" "${PS2R_UAM}" "${PS2R_DEKO_GEN}"
            "${PS2R_DEKO_DIR}/dk_ps2_variants.txt"
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
    DEPENDS "${PS2R_DEKO_DIR}/dk_shadergen.py"
            "${PS2R_DEKO_DIR}/dk_shader_sources.glsl" "${PS2R_DEKO_DIR}/dk_ps2_variants.txt"
    COMMENT "deko3d: shaders compiled by uam"
    VERBATIM)
target_include_directories(ps2r_render_deko PRIVATE "${PS2R_DEKO_GEN}")
