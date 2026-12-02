#include "helpers.hpp"
#include "globals.hpp"

bool driveUntilClose(int threshold, int speed, int timeoutMs) {

    int elapsed = 0;

    while (elapsed < timeoutMs) {

        int distance = clawSensor.get();

        if (distance > 0 && distance < threshold) {
            break;
        }

        chassis.arcade(-speed, 0);

        pros::delay(20);
        elapsed += 20;
    }

    chassis.arcade(0, 0);

    return elapsed < timeoutMs;
}