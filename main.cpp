//*********************************************
// Name: Nolan Wan
//
// 2D Limb Simulator
//
// Date: 2026-12-26.
//
//*********************************************

#include <iostream>
#include <algorithm>
#include "limb.h"
#include "raylib.h"

void draw_joint_labels(Vector2 hip_px, Vector2 knee_px, Vector2 foot_px) {
    DrawText("Hip", static_cast<int>(hip_px.x) + 10, static_cast<int>(hip_px.y) - 50, 30, RAYWHITE);
    DrawText("Knee", static_cast<int>(knee_px.x) + 30, static_cast<int>(knee_px.y) - 40, 30, RAYWHITE);
    DrawText("Foot", static_cast<int>(foot_px.x) + 17, static_cast<int>(foot_px.y) + 17, 30, RED);
}

void draw_slider_knob(double value, float min_val, float max_val, float track_y, float track_start_x, float track_end_x) {
    float t = (static_cast<float>(value) - min_val) / (max_val - min_val);
    t = std::max(0.0f, std::min(1.0f, t));
    float knob_x = track_start_x + t * (track_end_x - track_start_x);
    DrawCircleV({knob_x, track_y}, 12.0f, {66, 207, 227, 255});
}

int main() {

    // Window & viewport setup
    const int screen_width = 1400;
    const int screen_height = 1000;

    const float panel_margin_x = 20.0f;
    const float panel_x = panel_margin_x;
    const float panel_y = 640.0f;

    const float panel_width = static_cast<float>(screen_width) - 2.0f * panel_margin_x;
    const float panel_height = static_cast<float>(screen_height) - panel_y - 30.0f;

    const float track_start_x = 300.0f;
    const float track_end_x = panel_x + panel_width - 170.0f;

    const float row_step_y = 55.0f;
    const float first_track_y = panel_y + row_step_y;

    const float track_thickness = 5.0f;

    const int slider_label_x = static_cast<int>(panel_x) + 20;
    const int slider_font_size = 25;
    const int label_y_offset = -13;

    Limb limb;

    limb.update_thigh_length_cm(30.0);
    limb.update_shin_length_cm(30.0);
    limb.update_hip_angle_deg(-22.5);
    limb.update_knee_angle_deg(70.0);

    Vector2 hip_anchor = { 700.0f, 160.0f };
    const double pixels_per_cm = 3.5;

    InitWindow(screen_width, screen_height, "2D Limb Simulator");
    SetTargetFPS(60);

    // Main render loop
    while (!WindowShouldClose()) {
        BeginDrawing();
        // Limb configuration
        Limb::ErrorCode status_rom;
        Limb::ErrorCode status_dims;

        double thigh_length = limb.get_thigh_length_cm();
        double shin_length = limb.get_shin_length_cm();
        double hip_angle = limb.get_hip_angle_deg();
        double knee_angle = limb.get_knee_angle_deg();

        ClearBackground({13, 19, 31, 255});

        DrawText("2D KINEMATIC PROSTHETIC LIMB SIMULATOR", 30,
            20, 36, RAYWHITE);
        DrawText("Hip & Knee Kinematics, ROM & Reachability",
            30, 60, 25, RAYWHITE);

        Limb::Point2D knee_cm = limb.knee_position(thigh_length, hip_angle);
        Limb::Point2D foot_cm = limb.foot_position(shin_length, hip_angle, knee_angle, knee_cm);

        Vector2 knee_px = point_to_screen(knee_cm, hip_anchor, static_cast<float>(pixels_per_cm));
        Vector2 foot_px = point_to_screen(foot_cm, hip_anchor, static_cast<float>(pixels_per_cm));

        DrawRectangleRounded({panel_x, panel_y, panel_width, panel_height},
            0.15f, 2, {28, 41, 55, 255});

        for (int i = 0; i < 4; i++) {
            float y = first_track_y + row_step_y * static_cast<float>(i);
            DrawLineEx( {track_start_x, y} , {track_end_x, y},
            track_thickness, {52, 68, 84, 255});
        }

        draw_slider_knob(thigh_length, -20.0f, 80.0f,
            first_track_y, track_start_x, track_end_x);
        draw_slider_knob(shin_length, -20.0f, 80.0f,
            first_track_y + row_step_y, track_start_x, track_end_x);
        draw_slider_knob(hip_angle, -110.0f, 65.0f,
            first_track_y + 2.0f * row_step_y, track_start_x, track_end_x);
        draw_slider_knob(knee_angle, -20.0f, 160.0f,
            first_track_y + 3.0f * row_step_y, track_start_x, track_end_x);

        DrawText("Thigh Length (cm)", slider_label_x, static_cast<int>(first_track_y) + label_y_offset, slider_font_size, RAYWHITE);
        DrawText("Shin Length (cm)",  slider_label_x, static_cast<int>(first_track_y + row_step_y) + label_y_offset, slider_font_size, RAYWHITE);
        DrawText("Hip Angle (deg)",   slider_label_x, static_cast<int>(first_track_y + 2.0f * row_step_y) + label_y_offset, slider_font_size, RAYWHITE);
        DrawText("Knee Angle (deg)",  slider_label_x, static_cast<int>(first_track_y + 3.0f * row_step_y) + label_y_offset, slider_font_size, RAYWHITE);

        DrawText(TextFormat("Foot: (%.1f, %.1f) cm", foot_cm.x, foot_cm.y), slider_label_x, 915, slider_font_size, RAYWHITE);
        DrawText(TextFormat("Length: %.1f cm", thigh_length + shin_length), slider_label_x + 300, 915, slider_font_size, RAYWHITE);

        bool rom_safe = limb.is_rom_safe(hip_angle, knee_angle, status_rom);
        DrawText("ROM: ", slider_label_x + 530, 915, slider_font_size, RAYWHITE);

        if (rom_safe) {
            DrawText("Safe", slider_label_x + 540 + MeasureText("ROM: ", slider_font_size), 915, slider_font_size, GREEN);
        } else {
            DrawText("Unsafe", slider_label_x + 540 + MeasureText("ROM: ", slider_font_size), 915, slider_font_size, RED);
            switch (status_rom) {
                case Limb::ErrorCode::HipBelowMinRange:
                    DrawText("(Hip < -90)", slider_label_x + 540 + MeasureText("ROM: Unsafe", slider_font_size), 915, slider_font_size, RAYWHITE);
                    break;
                case Limb::ErrorCode::HipAboveMaxRange:
                    DrawText("(Hip > 45)", slider_label_x + 540 + MeasureText("ROM: Unsafe ", slider_font_size), 915, slider_font_size, RAYWHITE);
                    break;
                case Limb::ErrorCode::KneeHyperextension:
                    DrawText("(Knee < 0)", slider_label_x + 540 + MeasureText("ROM: Unsafe ", slider_font_size), 915, slider_font_size, RAYWHITE);
                    break;
                case Limb::ErrorCode::KneeOverFlexion:
                    DrawText("(Knee > 140)", slider_label_x + 540 + MeasureText("ROM: Unsafe ", slider_font_size), 915, slider_font_size, RAYWHITE);
                    break;
                default:
                    DrawText("(Unknown ROM Error)", slider_label_x + 540 + MeasureText("ROM: Unsafe ", slider_font_size), 915, slider_font_size, RAYWHITE);
                    break;
            }
        }

        bool dims_valid = limb.has_valid_dimensions(thigh_length, shin_length, status_dims);
        DrawText("Dimensions: ", slider_label_x + 880, 915, slider_font_size, RAYWHITE);

        if (dims_valid) {
            DrawText("Valid", slider_label_x + 880 + MeasureText("Dimensions: ", slider_font_size), 915, slider_font_size, GREEN);
        } else {
            DrawText("Invalid", slider_label_x + 880 + MeasureText("Dimensions: ", slider_font_size), 915, slider_font_size, RED);
            switch (status_dims) {
                case Limb::ErrorCode::NonFiniteValue:
                    DrawText("(NaN/Inf)", slider_label_x + 880 + MeasureText("Dimensions: Invalid ", slider_font_size), 915, slider_font_size, RAYWHITE);
                    break;
                case Limb::ErrorCode::NonPositiveLength:
                    DrawText("(Len <= 0)", slider_label_x + 880 + MeasureText("Dimensions: Invalid ", slider_font_size), 915, slider_font_size, RAYWHITE);
                    break;
                case Limb::ErrorCode::ExcessiveLength:
                    DrawText("(Len > 60)", slider_label_x + 880 + MeasureText("Dimensions: Invalid ", slider_font_size), 915, slider_font_size, RAYWHITE);
                    break;
            }
        }

        Vector2 mouse = GetMousePosition();

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && mouse.x >= track_start_x - 10.0f
            && mouse.x <= track_end_x + 10.0f && mouse.y >= first_track_y - 15.0f
            && mouse.y <= first_track_y + 15.0f) {
            float t = (mouse.x - track_start_x) / (track_end_x - track_start_x);
            t = std::max(0.0f, std::min(1.0f, t));
            double new_thigh_length = static_cast<double>(t) * 100.0 - 20.0;
            limb.update_thigh_length_cm(new_thigh_length);
            thigh_length = limb.get_thigh_length_cm();
        }

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && mouse.x >= track_start_x - 10.0f
            && mouse.x <= track_end_x + 10.0f && mouse.y >= first_track_y + row_step_y - 15.0f
            && mouse.y <= first_track_y + row_step_y + 15.0f) {
            float t = (mouse.x - track_start_x) / (track_end_x - track_start_x);
            t = std::max(0.0f, std::min(1.0f, t));
            double new_shin_length = static_cast<double>(t) * 100.0 - 20.0;
            limb.update_shin_length_cm(new_shin_length);
            shin_length = limb.get_shin_length_cm();
        }

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && mouse.x >= track_start_x - 10.0f
            && mouse.x <= track_end_x + 10.0f && mouse.y >= first_track_y + 2.0f * row_step_y - 15.0f
            && mouse.y <= first_track_y + 2.0f * row_step_y + 15.0f) {
            float t = (mouse.x - track_start_x) / (track_end_x - track_start_x);
            t = std::max(0.0f, std::min(1.0f, t));
            double new_hip_angle = static_cast<double>(t) * 175.0 - 110.0;
            limb.update_hip_angle_deg(new_hip_angle);
            hip_angle = limb.get_hip_angle_deg();
        }

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && mouse.x >= track_start_x - 10.0f
            && mouse.x <= track_end_x + 10.0f && mouse.y >= first_track_y + 3.0f * row_step_y - 15.0f
            && mouse.y <= first_track_y + 3.0f * row_step_y + 15.0f) {
            float t = (mouse.x - track_start_x) / (track_end_x - track_start_x);
            t = std::max(0.0f, std::min(1.0f, t));
            double new_knee_angle = static_cast<double>(t) * 180 - 20;
            limb.update_knee_angle_deg(new_knee_angle);
            knee_angle = limb.get_knee_angle_deg();
        }

        DrawText(
            TextFormat("%.1f cm", thigh_length),
            static_cast<int>(track_end_x) + 30,
            static_cast<int>(first_track_y) + label_y_offset,
            slider_font_size,
            RAYWHITE
        );

        DrawText(
            TextFormat("%.1f cm", shin_length),
            static_cast<int>(track_end_x) + 30,
            static_cast<int>(first_track_y + row_step_y) + label_y_offset,
            slider_font_size,
            RAYWHITE
        );

        DrawText(
            TextFormat("%.1f deg", hip_angle),
            static_cast<int>(track_end_x) + 30,
            static_cast<int>(first_track_y + 2.0 * row_step_y) + label_y_offset,
            slider_font_size,
            RAYWHITE
        );

        DrawText(
            TextFormat("%.1f deg", knee_angle),
            static_cast<int>(track_end_x) + 30,
            static_cast<int>(first_track_y + 3.0 * row_step_y) + label_y_offset,
            slider_font_size,
            RAYWHITE
        );

        limb.draw_limb(hip_anchor, pixels_per_cm);

        draw_joint_labels(hip_anchor, knee_px, foot_px);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}