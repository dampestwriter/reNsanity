#include "te_display.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>

#include "engine/core/config/settings_file.h"
#include "engine/platform/ps2e/present_pacer.h"
#include "engine/platform/ps2e/ps2e_draw.h"
#include "graphics_internal.h"
#include "ps2e_seam.h"
#include "te_host.h"
#include "te_language.h"

namespace te::display {

namespace {

Settings g_settings;

void Persist(const char* key, const std::string& value) {
    const std::string& path = GetSettings().settings_path;
    if (path.empty()) return;
    std::string err;
    ps2r::SettingsFile::Set(path, key, value, &err);
}

}

void Apply() {
    ps2e_draw_presentation p{};
    p.aspect = PS2E_DRAW_ASPECT_16_9;
    p.fit = PS2E_DRAW_FIT_LETTERBOX;
    p.offset_x = g_settings.offset_x;
    p.offset_y = g_settings.offset_y;
    p.nearest = 0;
    p.vsync = 1;
    p.window_mode = 1;
    p.scale = g_settings.scale;
    p.render_width = 0;
    p.render_scale = -1.f;
    p.window_scale = 0;
    p.texture_filter = 0;
    p.flicker_merge = 1;
    p.edge_soften = 1;
    p.haze_direct = 1;
    gfx::SetPresentation(p);
    gfx::SetFrameRate(int(ps2r::ps2e::PresentPacer::Rate::Rate60));
}

void Configure(const Settings& settings) {
    g_settings = settings;
    g_settings.scale = std::clamp(g_settings.scale, 1, 4);
    g_settings.offset_x = std::clamp(g_settings.offset_x, -256, 256);
    g_settings.offset_y = std::clamp(g_settings.offset_y, -256, 256);
    g_settings.invert_camera = std::clamp(g_settings.invert_camera, 0, 3);
    Apply();
}

int CameraInversion() { return g_settings.invert_camera; }

void SetCameraInversion(int value) {
    value = std::clamp(value, 0, 3);
    if (value == g_settings.invert_camera) return;
    g_settings.invert_camera = value;
    Persist("video.invert_camera", std::to_string(value));
}

void MoveDisplay(float x, float y) {
    const float cx = std::clamp(x, -1.f, 1.f), cy = std::clamp(y, -1.f, 1.f);
    const int ox = int(std::lround(cx * 64.f)), oy = int(std::lround(cy * 32.f));
    if (ox == g_settings.offset_x && oy == g_settings.offset_y) return;
    g_settings.offset_x = ox;
    g_settings.offset_y = oy;
    Apply();
    Persist("video.custom_offset_x", std::to_string(ox));
    Persist("video.custom_offset_y", std::to_string(oy));
}

}

namespace {
constexpr ps2e_s32 kCameraSetting = 0;
constexpr ps2e_s32 kCameraChoices = 4;

struct CameraTexts {
    const char* language;
    const char* label;
    const char* choices[kCameraChoices];
};

const CameraTexts kCameraTexts[] = {
    {"english", "invert camera", {"off", "horizontal", "vertical", "both"}},
    {"french", "inverser la cam\xe9ra", {"off", "horizontal", "vertical", "les deux"}},
    {"german", "kamera invertieren", {"aus", "horizontal", "vertikal", "beide"}},
    {"spanish", "invertir c\xe1mara", {"desactivar", "horizontal", "vertical", "ambos"}},
    {"italian", "inverti telecamera", {"off", "orizzontale", "verticale", "entrambi"}},
};

const CameraTexts& CurrentCameraTexts() {
    const te::language::Table& t = te::language::Resolve();
    if (t.selected >= 0 && static_cast<size_t>(t.selected) < t.languages.size()) {
        const std::string& language = t.languages[static_cast<size_t>(t.selected)].text_language;
        for (const CameraTexts& texts : kCameraTexts)
            if (language == texts.language) return texts;
    }
    return kCameraTexts[0];
}

void CopyLabel(const char* label, ps2e_u32 out, ps2e_s32 size) {
    if (size <= 0) return;
    uint8_t* p = te::GuestPointer(out, static_cast<size_t>(size));
    if (!p) return;
    const size_t n = std::min(std::strlen(label), static_cast<size_t>(size) - 1);
    std::memcpy(p, label, n);
    p[n] = 0;
}
}

extern "C" {

ps2e_s32 ps2e_graphics_display_setting_count(void) { return 1; }

ps2e_s32 ps2e_graphics_display_setting_choices(ps2e_s32 setting) { return setting == kCameraSetting ? kCameraChoices : 0; }

void ps2e_graphics_display_setting_label(ps2e_s32 setting, ps2e_u32 out, ps2e_s32 size) {
    CopyLabel(setting == kCameraSetting ? CurrentCameraTexts().label : "", out, size);
}

void ps2e_graphics_display_setting_choice_label(ps2e_s32 setting, ps2e_s32 choice, ps2e_u32 out, ps2e_s32 size) {
    const bool camera = setting == kCameraSetting && choice >= 0 && choice < kCameraChoices;
    CopyLabel(camera ? CurrentCameraTexts().choices[choice] : "", out, size);
}

ps2e_s32 ps2e_graphics_display_setting_value(ps2e_s32 setting) {
    return setting == kCameraSetting ? te::display::CameraInversion() : 0;
}

void ps2e_graphics_set_display_setting(ps2e_s32 setting, ps2e_s32 choice) {
    if (setting == kCameraSetting) te::display::SetCameraInversion(choice);
}

ps2e_s32 ps2e_pads_camera_inversion(void) { return te::display::CameraInversion(); }

}
