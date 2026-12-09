#pragma once
#include "Motor.h"

class Slots {
  private:
    Motor leftMotor;
    Motor middleMotor;
    Motor rightMotor;
    Motor* motorArray[3]; // Array holding a pointers to all three motors. Used to loop through all motors.
    long targets[3]; // Stores target position for each motor.
    void initArrays(); // Calls multiple array initializers.
    void initTargets(); // Initializes 'targets' to store all zeros.
    void initMotorArray(); // Initializes 'motorArray' to store pointers to the motors.
    void initResults(); // Initializes 'results' to store all zeros.
    void genNewTargets(); // Generates random targets for each motor. On top of the random end position each motor does 6 full rotations, and 0, 2 or 4 extra rotations depending on its place in the sequence. 
    bool runMotors(); // Calls the 'run' method of the AccellStepper class on each motor.
    void resetMotors(); // Calls the 'resetPosition' method of the Motor class on each motor.
    void enableMotors(); // Sets the enable pin to LOW.
    void disableMotors(); // Sets the eneble pin to HIGH.
    void setTargets(); // Gives each motor its target from the 'targets' array.

  public:
    Slots();
    int results[3]; // Stores the latest result for each slot.
    unsigned long lastResultTime; // Stores a timestamp of the last time the slots stopped spinning.
    void prepareSpin(); // Executes a spin. Prepares motors and calls 'run'.
    void run(); // Runs the morors until they reach their target positions.
};
