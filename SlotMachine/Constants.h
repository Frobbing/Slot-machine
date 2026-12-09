#pragma once

#include <stdint.h>

static const long stepsPerRev = 1600; // Amount of steps the motors need to do for one full revolution.

static const int screenResultTimeout = 10000; // Amount of milliseconds the spin results are visible for.

static const int buttonPin = 11;

// Motor initialization

static const uint8_t leftMotorPins[2] = {2, 5};    // {Step, Dir}
static const uint8_t middleMotorPins[2] = {3, 6};  // {Step, Dir}
static const uint8_t rightMotorPins[2] = {4, 7};   // {Step, Dir}
static const uint8_t enablePin = 8;

// Score calculation
// There is a bonus symbol which always gives extra points.
// Getting multiple of the bonus symbol also gives a bonus multiplier.

static const int bonusSymbol = 0; // Bonus symbol index

static const int baseScore = 100; // Score to be multiplied by multipliers below.
static const int bonusPoint = 50; // Points for getting even a single bonus symbol.

// Multipliers for multiples of symbols
static const int defaultDoubleX = 2;
static const int bonusDoubleX = 5;
static const int defaultTripleX = 15;
static const int bonusTripleX = 80;

// Display initialization

static const uint8_t screenAddress = 0x26; // Address to write to. Required for I2C connection.
static const uint8_t screenWidth = 16;
static const uint8_t screenHeight = 2;
