
#include "main.h"
#include "globals.hpp"
#include "lift.hpp"
#include <cmath>

bool Lift::moveTo(double targetDegrees, int velocity, int timeoutMs) {

    leftCascadeMotor.move_absolute(targetDegrees, velocity);
    rightCascadeMotor.move_absolute(targetDegrees, velocity);

    int elapsed = 0;
    int settledCount = 0;

    while (elapsed < timeoutMs) {

        double leftPosition = leftCascadeMotor.get_position();
        double rightPosition = rightCascadeMotor.get_position();

        double leftError = std::fabs(targetDegrees - leftPosition);
        double rightError = std::fabs(targetDegrees - rightPosition);

        // Check if both motors reached target
        if (leftError < 5 && rightError < 5) {
            settledCount++;
        } else {
            settledCount = 0;
        }

        // Require 3 consecutive successful checks
        if (settledCount >= 3) {
            stop();
            return true;
        }

        pros::delay(10);
        elapsed += 10;
    }

    // Stop if target was not reached in time
    stop();

    return false;
}

void Lift::resetEncoder() {

    leftCascadeMotor.tare_position();
    rightCascadeMotor.tare_position();
}

double Lift::getPosition() {

    double leftPosition = leftCascadeMotor.get_position();
    double rightPosition = rightCascadeMotor.get_position();

    return (leftPosition + rightPosition) / 2.0;
}

void Lift::stop() {

    leftCascadeMotor.brake();
    rightCascadeMotor.brake();
}