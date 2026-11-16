#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep

pros::MotorGroup left_drive({-1, -19}, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
pros::MotorGroup right_drive({17, 20}, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);

// Cascade Motors
pros::Motor leftCascadeMotor(13, pros::v5::MotorGears::green, pros::v5::MotorUnits::degrees);
pros::Motor rightCascadeMotor(-14, pros::v5::MotorGears::green, pros::v5::MotorUnits::degrees);

//11 intake motor & 15 score motor
pros::Motor intakeMotor(11, pros::v5::MotorGears::green, pros::v5::MotorUnits::degrees);
pros::Motor scoreMotor(15, pros::v5::MotorGears::green, pros::v5::MotorUnits::degrees);

// End Effector Motor and Rotation Sensor
pros::Motor endEffectorMotor(9, pros::v5::MotorGears::green, pros::v5::MotorUnits::degrees);
pros::Rotation endEffectorRotation(-16);

lemlib::Drivetrain drivetrain(&left_drive, 
    &right_drive, 
    10.5, 
    lemlib::Omniwheel::NEW_325, 
    360,
    2);

pros::Imu imu(18);
pros::Rotation vertical_encoder(-10);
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
lemlib::ControllerSettings angular_controller(3, // proportional gain (kP)
                                              2, // integral gain (kI)
                                              40, // derivative gain (kD)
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