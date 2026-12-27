#include "limb.h"
#include <iostream>
#include <iomanip>
#include <cmath>

// Coordinate helper
Vector2 point_to_screen(Limb::Point2D point, Vector2 hip_anchor, float pixels_per_cm) {
    float x = static_cast<float>(point.x);
    float y = static_cast<float>(point.y);

    float x_vector2 = hip_anchor.x + x * pixels_per_cm;
    float y_vector2 = hip_anchor.y - y * pixels_per_cm;

    Vector2 newVector = {x_vector2, y_vector2};
    return newVector;
}

// Constructor
Limb::Limb(double thigh_length_cm, double shin_length_cm,
           double hip_angle_deg, double knee_angle_deg)
    : thigh_length_cm(thigh_length_cm)
    , shin_length_cm(shin_length_cm)
    , hip_angle_deg(hip_angle_deg)
    , knee_angle_deg(knee_angle_deg)
{
}

// Angle conversions
double Limb::deg_to_rad(double deg) const{
    const double PIE = 3.14159265358979323846;
    double rad = deg * PIE / 180.0;
    return rad;
}

double Limb::rad_to_deg(double rad) const{
    const double PIE = 3.14159265358979323846;
    double deg = rad * 180.0 / PIE;
    return deg;
}

// Getters
double Limb::get_thigh_length_cm() const {
    return thigh_length_cm;
}
double Limb::get_shin_length_cm() const {
    return shin_length_cm;
}
double Limb::get_hip_angle_deg() const {
    return hip_angle_deg;
}
double Limb::get_knee_angle_deg() const {
    return knee_angle_deg;
}

// Setters
void Limb::update_thigh_length_cm(double new_thigh_length_cm) {
    thigh_length_cm = new_thigh_length_cm;
}
void Limb::update_shin_length_cm(double new_shin_length_cm) {
    shin_length_cm = new_shin_length_cm;
}
void Limb::update_hip_angle_deg(double new_hip_angle_deg) {
    hip_angle_deg = new_hip_angle_deg;
}
void Limb::update_knee_angle_deg(double new_knee_angle_deg) {
    knee_angle_deg = new_knee_angle_deg;
}

// Kinematics
Limb::Point2D Limb::knee_position(double thigh_length, double hip_angle) const{
    Point2D point;
    double theta_hip = deg_to_rad(hip_angle - 90.0);

    point.x = thigh_length * std::cos(theta_hip);
    point.y = thigh_length * std::sin(theta_hip);

    return point;
}

Limb::Point2D Limb::foot_position(double shin_length,
        double hip_angle, double knee_angle, Point2D knee_coordinates) const{
    Point2D point;
    double theta_hip = deg_to_rad(hip_angle - 90.0);
    double theta_knee = deg_to_rad(knee_angle);

    point.x = knee_coordinates.x + shin_length * std::cos(theta_knee + theta_hip);
    point.y = knee_coordinates.y + shin_length * std::sin(theta_knee + theta_hip);

    return point;
}

// Validation & constraints
bool Limb::has_valid_dimensions(double thigh_length, double shin_length, Limb::ErrorCode &status) const{
    status = Limb::ErrorCode::None;

    if (!std::isfinite(thigh_length) || !std::isfinite(shin_length)) {
        status = Limb::ErrorCode::NonFiniteValue;
        return false;
    }

    if (thigh_length <= 0.0 || shin_length <= 0.0) {
        status = Limb::ErrorCode::NonPositiveLength;
        return false;
    }

    if (thigh_length > 60.0 || shin_length > 60.0) {
        status = Limb::ErrorCode::ExcessiveLength;
        return false;
    }

    return true;
}

bool Limb::is_rom_safe(double hip_angle, double knee_angle, Limb::ErrorCode &status) const{
    status = Limb::ErrorCode::None;

    if (hip_angle > 45.0) {
        status = Limb::ErrorCode::HipAboveMaxRange;
        return false;
    }
    if (hip_angle < -90.0) {
        status = Limb::ErrorCode::HipBelowMinRange;
        return false;
    }

    if (knee_angle < 0.0) {
        status = Limb::ErrorCode::KneeHyperextension;
        return false;
    }
    if (knee_angle > 140.0) {
        status = Limb::ErrorCode::KneeOverFlexion;
        return false;
    }

    return true;
}

bool Limb::is_point_reachable(Point2D target, double thigh_length, double shin_length) const {
    double distance = std::sqrt(target.x * target.x + target.y * target.y);

    if (distance > (shin_length + thigh_length)) {
        return false;
    }
    if (distance < std::fabs(thigh_length - shin_length)) {
        return false;
    }

    return true;
}

// Rendering
void Limb::draw_limb(Vector2 hip_anchor, double pixels_per_cm, Color color_limb,
        Color color_joint) const {
    double thigh_length = get_thigh_length_cm();
    double shin_length = get_shin_length_cm();
    double hip_angle = get_hip_angle_deg();
    double knee_angle = get_knee_angle_deg();
    double shin_rad = deg_to_rad(hip_angle - 90.0 + knee_angle);

    Limb::Point2D knee_pos = knee_position(thigh_length, hip_angle);
    Limb::Point2D foot_pos = foot_position(shin_length, hip_angle, knee_angle, knee_pos);

    Vector2 knee_coordinates = point_to_screen(knee_pos, hip_anchor, pixels_per_cm);
    Vector2 foot_coordinates = point_to_screen(foot_pos, hip_anchor, pixels_per_cm);

    DrawLineEx(hip_anchor, knee_coordinates, 25, color_limb);

    DrawLineEx(knee_coordinates, foot_coordinates, 17.0f, LIGHTGRAY);

    if (shin_length > 15.0) {
        float inset_px = 40.0f;
        float collar_len_px = 20.0f;

        Vector2 collar_1_start;
        collar_1_start.x = knee_coordinates.x + inset_px * std::cos(shin_rad);
        collar_1_start.y = knee_coordinates.y - inset_px * std::sin(shin_rad);

        Vector2 collar_1_end;
        collar_1_end.x = knee_coordinates.x + (inset_px + collar_len_px) * std::cos(shin_rad);
        collar_1_end.y = knee_coordinates.y - (inset_px + collar_len_px) * std::sin(shin_rad);

        Vector2 collar_2_start;
        collar_2_start.x = foot_coordinates.x - inset_px * std::cos(shin_rad);
        collar_2_start.y = foot_coordinates.y + inset_px * std::sin(shin_rad);

        Vector2 collar_2_end;
        collar_2_end.x = foot_coordinates.x - (inset_px + collar_len_px) * std::cos(shin_rad);
        collar_2_end.y = foot_coordinates.y + (inset_px + collar_len_px) * std::sin(shin_rad);

        DrawLineEx(collar_1_start, collar_1_end, 30.0f, color_limb);
        DrawLineEx(collar_2_start, collar_2_end, 30.0f, color_limb);
    }

    double theta_hip = deg_to_rad(hip_angle - 90.0);
    double ux = std::cos(theta_hip);
    double uy = std::sin(theta_hip);
    double px = -uy;
    double py = ux;

    double back_cm = -14.0;
    double front_cm = 6.0;
    double half_w_back_cm = 12.0;
    double half_w_front_cm = 7.5;

    auto socket_pt = [&](double along_cm, double perp_cm) -> Vector2 {
        double x_cm = along_cm * ux + perp_cm * px;
        double y_cm = along_cm * uy + perp_cm * py;
        return {
            hip_anchor.x + static_cast<float>(x_cm * pixels_per_cm),
            hip_anchor.y - static_cast<float>(y_cm * pixels_per_cm)
        };
    };

    Vector2 s0 = socket_pt(back_cm, -half_w_back_cm);
    Vector2 s1 = socket_pt(front_cm, -half_w_front_cm);
    Vector2 s2 = socket_pt(front_cm, half_w_front_cm);
    Vector2 s3 = socket_pt(back_cm, half_w_back_cm);

    Color socket_color = {62, 204, 228, 255};
    float socket_thick = 5.0f;
    DrawLineEx(s0, s1, socket_thick, socket_color);
    DrawLineEx(s1, s2, socket_thick, socket_color);
    DrawLineEx(s2, s3, socket_thick, socket_color);
    DrawLineEx(s3, s0, socket_thick, socket_color);

    Vector2 toe_coordinates;
    toe_coordinates.x = foot_coordinates.x + 75 * std::sin(shin_rad);
    toe_coordinates.y = foot_coordinates.y + 75 * std::cos(shin_rad);

    DrawLineEx(foot_coordinates, toe_coordinates, 35, {51, 127, 144, 255});

    DrawCircleV(hip_anchor, 20.0f, color_joint);
    DrawCircleV(knee_coordinates, 20.0f, color_joint);
    DrawCircleV(foot_coordinates, 16.0f, color_joint);

    double sim_hip_rad = deg_to_rad(hip_angle - 90.0);
    double vx = std::cos(sim_hip_rad);
    double vy = std::sin(sim_hip_rad);

    double ref_sim_rad = deg_to_rad(0.0 - 90.0);
    double rx = std::cos(ref_sim_rad);
    double ry = std::sin(ref_sim_rad);

    float thigh_raylib_deg = static_cast<float>(rad_to_deg(std::atan2(-vy, vx)));
    float ref_raylib_deg = static_cast<float>(rad_to_deg(std::atan2(-ry, rx)));

    float delta = thigh_raylib_deg - ref_raylib_deg;
    while (delta > 180.0f) delta -= 360.0f;
    while (delta < -180.0f) delta += 360.0f;

    if (std::fabs(delta) > 0.01f) {
        float start_deg = std::min(ref_raylib_deg, ref_raylib_deg + delta);
        float end_deg = std::max(ref_raylib_deg, ref_raylib_deg + delta);

        DrawRing(hip_anchor, 53.0f, 45.0f, start_deg, end_deg, 32, YELLOW);
    }

    double ref_knee_rad = deg_to_rad(hip_angle - 90.0);
    double kx_ref = std::cos(ref_knee_rad);
    double ky_ref = std::sin(ref_knee_rad);

    double kx_cur = std::cos(shin_rad);
    double ky_cur = std::sin(shin_rad);

    float knee_cur_raylib_deg = static_cast<float>(rad_to_deg(std::atan2(-ky_cur, kx_cur)));
    float knee_ref_raylib_deg = static_cast<float>(rad_to_deg(std::atan2(-ky_ref, kx_ref)));

    float knee_delta = knee_cur_raylib_deg - knee_ref_raylib_deg;
    while (knee_delta > 180.0f) knee_delta -= 360.0f;
    while (knee_delta < -180.0f) knee_delta += 360.0f;

    if (std::fabs(knee_delta) > 0.01f) {
        float knee_start_deg = std::min(knee_ref_raylib_deg, knee_ref_raylib_deg + knee_delta);
        float knee_end_deg = std::max(knee_ref_raylib_deg, knee_ref_raylib_deg + knee_delta);

        DrawRing(knee_coordinates, 53.0f, 45.0f, knee_start_deg, knee_end_deg, 32, YELLOW);
    }
}