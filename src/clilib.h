#ifndef CLILIB_H

#define CLILIB_H

#include "htlib.h"
#include <cstdint>
namespace cli
{
ht::DayData inputTodayData(uint8_t whichDay, uint8_t drinkCount,
			   uint8_t stepCount, uint8_t sleepCount);
int exit();
void inputMenu();
void mainMenu();
void recommendMenu();
void resetData();
void resetMenu();
} // namespace cli

#endif
