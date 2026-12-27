//
// Created by Nolan Wan on 2026-12-19.
//

#ifndef LIMBSIMULATOR_LIMB_H
#define LIMBSIMULATOR_LIMB_H

#include <raylib.h>

class Limb {
public:
    enum class ErrorCode {
        None,
        NonFiniteValue,
        NonPositiveLength,
        ExcessiveLength,
        HipBelowMinRange,
        HipAboveMaxRange,
        KneeHyperextension,
        KneeOverFlexion
    };

    struct Point2D {
        double x = 0.0;
        double y = 0.0;
    };

    Limb(double thigh_length_cm = 43.0, double shin_length_cm = 41.0,
         double hip_angle_deg = -90.0, double knee_angle_deg = 0.0);

    // Getters
    double get_thigh_length_cm() const;
    double get_shin_length_cm() const;
    double get_hip_angle_deg() const;
    double get_knee_angle_deg() const;

    // Setters
    void update_thigh_length_cm(double new_thigh_length_cm);
    void update_shin_length_cm(double new_shin_length_cm);
    void update_hip_angle_deg(double new_hip_angle_deg);
    void update_knee_angle_deg(double new_knee_angle_deg);

    // Kinematics
    Point2D knee_position(double thigh_length, double hip_angle) const;
    Point2D foot_position(double shin_length, double hip_angle,
                          double knee_angle, Point2D knee_coordinates) const;

    // Validation & constraints
    bool has_valid_dimensions(double thigh_length_cm, double shin_length_cm, Limb::ErrorCode &status) const;
    bool is_rom_safe(double hip_angle_deg, double knee_angle_deg, Limb::ErrorCode &status) const;
    bool is_point_reachable(Point2D target, double thigh_length, double shin_length) const;

    // Rendering
    void draw_limb(Vector2 hip_anchor, double pixels_per_cm, Color color_limb = SKYBLUE,
                   Color color_joint = RAYWHITE) const;

private:
    double thigh_length_cm;
    double shin_length_cm;
    double hip_angle_deg;
    double knee_angle_deg;

    double deg_to_rad(double deg) const;
    double rad_to_deg(double rad) const;
};

Vector2 point_to_screen(Limb::Point2D point, Vector2 hip_anchor, float pixels_per_cm);

#endif //LIMBSIMULATOR_LIMB_H