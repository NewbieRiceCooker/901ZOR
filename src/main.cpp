#include "main.h"
#include "globals.hpp"
#include "helpers.hpp"
#include "lemlib/api.hpp" // IWYU pragma: keep


/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	pros::lcd::initialize();
    chassis.calibrate(); // Calibrate sensors


    left_drive.set_gearing(pros::MotorGears::blue, 0);
	left_drive.set_gearing(pros::MotorGears::green, 1);
	left_drive.set_gearing(pros::MotorGears::blue, 2);
	right_drive.set_gearing(pros::MotorGears::blue, 0);
	right_drive.set_gearing(pros::MotorGears::green, 1);
	right_drive.set_gearing(pros::MotorGears::blue, 2);

	leftCascadeMotor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    rightCascadeMotor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    


	
    if (screenTask == nullptr) {
        screenTask = new pros::Task([] {
            while (true) {
                pros::lcd::print(0, "X: %f", chassis.getPose().x);
                pros::lcd::print(1, "Y: %f", chassis.getPose().y);
                pros::lcd::print(2, "Theta: %f", chassis.getPose().theta);
				pros::lcd::print(3, "Lift Position: %f", lift.getPosition());
				pros::lcd::print(4, "Claw Sensor: %dmm", clawSensor.get_distance());

                pros::delay(50);
            }
        });
    }
		
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {
	
	chassis.setPose(0, -60, 180);
	lift.moveTo(150, 100, 2500);
	toggleMotor.move(127);
	pros::delay(500);
	toggleMotor.move(0);
	chassis.moveToPose(20,-48,270,5000,{.forwards=false, .minSpeed = 50},false);
	pros::delay(500);
	clawPneumatic.toggle(); //score
	pros::delay(500);
	chassis.arcade(127,0);
	clawPneumatic.toggle();
	pros::delay(250);
	chassis.turnToHeading(310, 500); //turn
	lift.moveTo(0, 100, 2500);
	chassis.moveToPose(21,-61,310,7000,{.forwards=false, .minSpeed = 50},true); //align
	chassis.arcade(-127,0);
	
	pros::delay(1000);
	
	chassis.swingToHeading(0, DriveSide::LEFT ,500, {}, false);
	
	chassis.arcade(-127,0);
	clawPneumatic.toggle();
	pros::delay(500);
	chassis.arcade(0,0);
	clawPneumatic.toggle(); //grab the cone on wall
	
	lift.moveTo(300, 100, 2500);
	chassis.moveToPose(-5, -46,310,5000,{.minSpeed = 50},false);
	chassis.moveToPose(16,-50,270,3500,{.forwards=false, .minSpeed = 50},false);

	pros::delay(500);

	clawPneumatic.toggle();

	lift.moveTo(0, 100, 2500);
	chassis.moveToPose(0,-48,270,3000,{.minSpeed = 50},false);
	chassis.turnToHeading(222,500,{},false);
	driveUntilClose(150, 40, 3000);
	chassis.cancelMotion();
	clawPneumatic.toggle();
	pros::delay(250);
	lift.moveTo(400, 100, 2500);
	chassis.turnToHeading(0, 500,{},false);
	chassis.moveToPose(22,-45,0,3500,{.forwards=false, .minSpeed = 50},false);
	pros::delay(500);
	clawPneumatic.toggle();

	
	
	
	
	

	

	

	
}

/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */
void opcontrol() {
	pros::Controller master(pros::E_CONTROLLER_MASTER);
	


	while (true) {
		

		// Arcade control scheme
		int dir = master.get_analog(ANALOG_LEFT_Y);    // Gets amount forward/backward from left joystick
		int turn = master.get_analog(ANALOG_RIGHT_X);  // Gets the turn left/right from right joystick
		chassis.arcade(dir, turn);   
                         // Sets right motor voltage
		pros::delay(20);                               // Run for 20 ms then update


		if (master.get_digital(DIGITAL_R1)){
			
			leftCascadeMotor.move(127);
			rightCascadeMotor.move(127);
		}
		else if (master.get_digital(DIGITAL_R2) && (leftCascadeMotor.get_position() > 0 || rightCascadeMotor.get_position() > 0)){
			leftCascadeMotor.move(-127);
			rightCascadeMotor.move(-127);
		}
		else {
			leftCascadeMotor.brake();
			rightCascadeMotor.brake();
		}
		if (master.get_digital_new_press(DIGITAL_L1)){
			clawPneumatic.toggle();
		}

		if (master.get_digital(DIGITAL_L2)){
			toggleMotor.move(127);
		}
		else if (master.get_digital(DIGITAL_Y)){
			toggleMotor.move(-127);
		}
		else {
			toggleMotor.move(0);
		}

		if (clawSensor.get_distance() < 120){
			master.rumble("...");
		}
		
	}
}