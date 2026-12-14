#include "Arduino.h"
#include "Main.h"

Main::Main() 
    : slots()
{
  buttonState = HIGH;
  screen.changeState(IDLE);
}

void Main::beginScreen() {
  screen.begin();
}

void Main::spin() {
  slots.prepareTargets();
  int score = calculateScore();
  String scoreText = getSymText();
  screen.changeState(SPINNING, score, scoreText);
  screen.updateScreen();
  slots.spin();
}

void Main::run() {
  int newButtonState = digitalRead(buttonPin);
  // Check if the button has been pressed.
  if(newButtonState == HIGH && buttonState == LOW) {
    spin();
  }
  screen.updateScreen();
  buttonState = newButtonState;

  switch (screen.getState()) {
    case SPINNING:
      // A spin blocks the program so reaching this means the spin has ended.
      screen.changeState(RESULT);
      break;
    case RESULT:
      // Reset screen to idle once a specific time has passed.
      if (millis() - slots.lastResultTime > screenResultTimeout) {
        screen.changeState(IDLE);
      }
      break;
  }
}

void Main::sort(int (&array)[3]) {
  if (array[0] > array[1]) {
    int t = array[0];
    array[0] = array[1];
    array[1] = t; 
  }
  if (array[1] > array[2]) {
    int t = array[1];
    array[1] = array[2];
    array[2] = t; 
  }
  if (array[0] > array[1]) {
    int t = array[0];
    array[0] = array[1];
    array[1] = t;
  }
}

int Main::calculateScore() {
  int score = 0;
  
  int bonusCount = 0;
  for(int symbol : slots.results) {
    if(symbol == bonusSymbol) {
      bonusCount++;
    }
  }

  switch (bonusCount) {
    case 3: score = baseScore * bonusTripleX; return score;
    case 2: score = baseScore * bonusDoubleX; return score;
    case 1: score = baseScore + bonusPoint; break;
    default: break;
  }

  // 'sortedResults = slots.results' doesn't work.
  int sortedResults[3] = {slots.results[0], slots.results[1], slots.results[2]};
  sort(sortedResults);

  // Check for triple. If both ends of the sorted array are equal, all the elements are equal.
  if(sortedResults[0] == sortedResults[2]) {
    score += baseScore * defaultTripleX;
    return score;
  }
  // Check for double
  if(sortedResults[0] == sortedResults[1] || sortedResults[1] == sortedResults[2]) {
    score += baseScore * defaultDoubleX;
    return score;
  }
  
  return score;
}

String Main::getSymText() {
  String sym1 = toSymbol(slots.results[0]);
  String sym2 = toSymbol(slots.results[1]);
  String sym3 = toSymbol(slots.results[2]);

  return " " + sym1 + "  " + sym2 + "  " + sym3 + "  ";
}

String Main::toSymbol(int symId) {
  switch (symId) {
    case 0: return "svn";
    case 1: return "bar";
    case 2: return "bel";
    case 3: return "dia";
    case 4: return "chr";
    case 5: return "lmn";
    case 6: return "org";
    case 7: return "grp";
    default: return "err";
  }
}

