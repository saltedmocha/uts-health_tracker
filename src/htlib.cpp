#include "htlib.h"

void ht::addTodayData(WeeklyData *weekData, DayData todayData)
{
	weekData->dailyData.push_back(todayData);
}
