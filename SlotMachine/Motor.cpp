#include "Motor.h"

Motor::Motor(const uint8_t (&pins)[2])
      : stepper(1, pins[0], pins[1])
{
  stepper.setMaxSpeed(stepsPerRev);
  stepper.setAcceleration(stepsPerRev/4.0f);
  stepper.setCurrentPosition(0);
  offset = 0;
}

void Motor::resetPosition() {
  long pos = stepper.currentPosition();
  offset = (((offset + pos) % stepsPerRev) + stepsPerRev) % stepsPerRev; // '(offset + pos) % stepsPerRev' is the pure offset. The other stuff flips it.
  stepper.setCurrentPosition(0);
  stepper.moveTo(0); // Wipes any remaining target.
}

void Motor::moveTo(long distance) {
  // Patched to reverse direction
  // 'stepper.moveTo(distance + (stepsPerRev - offset))' is the non-reversed version
  int target = distance % stepsPerRev;
  long spins = distance - target;
  long reverse = ((offset - target) % stepsPerRev + stepsPerRev) % stepsPerRev;
  stepper.moveTo(-(spins + reverse));

}
