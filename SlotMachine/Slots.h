#pragma once
#include "Motor.h"
#include <MultiStepper.h>

class Slots {
  private:
    Motor leftMotor;
    Motor middleMotor;
    Motor rightMotor;
    Motor* motorArray[3];
    long targets[3];
    void initArrays();
    void initTargets();
    void initMotorArray();
    void initResults();
    void genNewTargets();
    bool runMotors();
    void updateTargets();
    void resetMotors();
    void enableMotors();
    void disableMotors();
    void setTargets();

  public:
    Slots();
    int results[3];
    unsigned long lastResultTime;
    bool isRunning();
    void startSpin();
    void run();

};
