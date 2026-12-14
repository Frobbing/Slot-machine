#include "Main.h"

Main main;

void setup() {
  main.beginScreen(); // See main.h
  pinMode(enablePin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  randomSeed(analogRead(A3)); // Open input pin A3, generates random noise for seed. 
}

void loop() {
  main.run(); // See main.h
}
