#pragma once
#include "Constants.h"
#include <AccelStepper.h>

class Motor {
  private:

  public:
    Motor(const uint8_t (&pins)[2]);
    AccelStepper stepper; // AccelStepper instance for this motor.
    long offset; // Distance from a default position. Used to calculate relative position.
    void resetPosition(); // Saves current offset and sets current position to 0. 
    void moveTo(long distance); // Calls 'moveTo' from the AccelStepper class. Final target position is 'distance' + 'offset'.
};
