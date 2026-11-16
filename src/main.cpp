#include "main.h"
#include "globals.hpp"
#include "helpers.hpp"
#include "lemlib/api.hpp" // IWYU pragma: keep
/**
 * A callback function for LLEMU's center button.
 *
 * When this callback is fired, it will toggle line 2 of the LCD text between
 * "I was pressed!" and nothing.
 */
void on_center_button() {
	static bool pressed = false;
	pressed = !pressed;
	if (pressed) {
		
	} else {
		
	}
}

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	pros::lcd::initialize();
    chassis.calibrate(); // Calibrate sensors


    endEffectorMotor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    leftCascadeMotor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    rightCascadeMotor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    endEffectorRotation.reset_position();



    if (screenTask == nullptr) {
        screenTask = new pros::Task([] {
            while (true) {
                pros::lcd::print(0, "X: %f", chassis.getPose().x);
                pros::lcd::print(1, "Y: %f", chassis.getPose().y);
                pros::lcd::print(2, "Theta: %f", chassis.getPose().theta);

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
	chassis.setPose(0, 0, 0);
	//chassis.turnToHeading(180, 10000); // turns the robot to face 180 degrees,
	//chassis.moveToPoint(0, 24, 10000, {});
	chassis.moveToPose(24,24,90,10000);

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
	bool isExtended = false;





	while (true) {

		// Arcade control scheme
		int dir = master.get_analog(ANALOG_LEFT_Y);    // Gets amount forward/backward from left joystick
		int turn = master.get_analog(ANALOG_RIGHT_X);  // Gets the turn left/right from right joystick
		chassis.arcade(dir, turn);           // Sets right motor voltage
		                           // Run for 20 ms then update

		if (master.get_digital(DIGITAL_R2)){
			
			leftCascadeMotor.move(127);
			rightCascadeMotor.move(127);
		}
		else if (master.get_digital(DIGITAL_R1) && (leftCascadeMotor.get_position() > 0 || rightCascadeMotor.get_position() > 0)){
			leftCascadeMotor.move(-127);
			rightCascadeMotor.move(-127);
		}
		else{
			leftCascadeMotor.move(0);
			rightCascadeMotor.move(0);
		}

		if (master.get_digital(DIGITAL_L2)){
			intakeMotor.move(127);
			scoreMotor.move(-127);
		}

		else if (master.get_digital(DIGITAL_L1)){
			intakeMotor.move(-127);
			scoreMotor.move(127);
		}
		else{
			intakeMotor.move(0);
			scoreMotor.move(0);
		}
		
		/*if (master.get_digital_new_press(DIGITAL_LEFT)){
			isExtended = !isExtended;
		}
		toggleEndEffector(isExtended);
		*/

		if (master.get_digital(DIGITAL_RIGHT)){
			endEffectorMotor.move(127);
			
			
		}
		else if (master.get_digital(DIGITAL_Y)){
			endEffectorMotor.move(-127);
		}
		else{
			endEffectorMotor.brake();
		}	
		pros::delay(20);    
	}
}