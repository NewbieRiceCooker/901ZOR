#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "lift.hpp"

pros::MotorGroup left_drive({-13, -11, -12});
pros::MotorGroup right_drive({19, 20, 18});

// Cascade Motors
pros::Motor leftCascadeMotor(-1, pros::v5::MotorGears::green, pros::v5::MotorUnits::degrees);
pros::Motor rightCascadeMotor(10, pros::v5::MotorGears::green, pros::v5::MotorUnits::degrees);

//11 intake motor & 15 score motor
pros::Motor toggleMotor(-9, pros::MotorGears::green, pros::MotorUnits::degrees);

pros::adi::Pneumatics clawPneumatic('D', false);

lemlib::Drivetrain drivetrain(&left_drive, 
    &right_drive, 
    10.5, 
    lemlib::Omniwheel::NEW_325, 
    360,
    2);

pros::Imu imu(6);
pros::Rotation vertical_encoder(-7);
lemlib::TrackingWheel vertical_tracking_wheel(&vertical_encoder, lemlib::Omniwheel::NEW_2,0);

lemlib::OdomSensors sensors(&vertical_tracking_wheel, // vertical tracking wheel 1, set to null
                            nullptr, // vertical tracking wheel 2, set to nullptr as we are using IMEs
                            nullptr, // horizontal tracking wheel 1
                            nullptr, // horizontal tracking wheel 2, set to nullptr as we don't have a second one
                            &imu // inertial sensor
);

// lateral PID controller
lemlib::ControllerSettings lateral_controller(20, // proportional gain (kP)
                                              0, // integral gain (kI)
                                              100, // derivative gain (kD)
                                              3, // anti windup
                                              1, // small error range, in inches
                                              100, // small error range timeout, in milliseconds
                                              3, // large error range, in inches
                                              500, // large error range timeout, in milliseconds
                                              20 // maximum acceleration (slew)
);

// angular PID controller
lemlib::ControllerSettings angular_controller(2, // proportional gain (kP)
                                              0, // integral gain (kI)
                                              18, // derivative gain (kD)
                                              3, // anti windup
                                              1, // small error range, in degrees
                                              100, // small error range timeout, in milliseconds
                                              3, // large error range, in degrees
                                              500, // large error range timeout, in milliseconds
                                              0 // maximum acceleration (slew)
);

lemlib::Chassis chassis(drivetrain,  
    lateral_controller, 
    angular_controller,
    sensors);

pros::Task* screenTask = nullptr;

Lift lift;

pros::Distance clawSensor(5);