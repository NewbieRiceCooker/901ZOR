#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "lift.hpp"

extern pros::Motor leftCascadeMotor;
extern pros::Motor rightCascadeMotor;

extern pros::MotorGroup left_drive;
extern pros::MotorGroup right_drive;

extern pros::Motor toggleMotor;

extern pros::adi::Pneumatics clawPneumatic;

extern lemlib::Drivetrain drivetrain;

extern pros::Imu imu;
extern pros::Rotation vertical_encoder;
extern lemlib::TrackingWheel vertical_tracking_wheel;

extern lemlib::OdomSensors sensors;

extern lemlib::ControllerSettings lateral_controller;
extern lemlib::ControllerSettings angular_controller;

extern lemlib::Chassis chassis;

extern pros::Task* screenTask;

extern Lift lift;

extern pros::Distance clawSensor;