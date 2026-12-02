#pragma once

class Lift {
public:
    bool moveTo(double targetDegrees,
                int velocity = 100,
                int timeoutMs = 2500);

    void resetEncoder();

    double getPosition();

    void stop();
};