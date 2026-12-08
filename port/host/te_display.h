#pragma once

namespace te::display {

struct Settings {
    int scale = 1;
    int offset_x = 0;
    int offset_y = 0;
    int invert_camera = 0;
};

void Configure(const Settings& settings);

void MoveDisplay(float x, float y);

int CameraInversion();

void SetCameraInversion(int value);

void Apply();

}
