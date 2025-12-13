#ifndef CLILIB_H

#define CLILIB_H

#include "htlib.h"
#include <cstdint>
DayData inputTodayData(uint8_t whichDay, uint8_t drinkCount, uint8_t stepCount,
		       uint8_t sleepCount);
void exit();
void inputMenu(int option);
void mainMenu();
void recommendMenu();
void resetData();
void resetMenu();
#endif
