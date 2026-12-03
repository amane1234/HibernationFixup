//
//  gmtime.cpp
//  HibernationFixup
//
//  Copyright © 2019 lvs1974. All rights reserved.
//

#include <stdint.h>
#include <sys/time.h>
#include <stddef.h>

#include "gmtime.h"

bool isLeapYear(int year)
{
	return ((year % 4 == 0) && (year % 100 != 0)) || (year % 400 == 0);
}

int daysInYear(int year)
{
	return isLeapYear(year) ? 366 : 365;
}

// month is 1-based (1 = January)
int daysInMonth(int month, int year)
{
	static const int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if ((month == 2) && (daysInYear(year) == 366)) return 29;
	else return days[month];
}

// days is 0-based (0 = January 1st, 1970); on return it is the 0-based day of the year
int reduceDaysToYear(time_t &days) {
	int year;
	for (year = 1970; days >= daysInYear(year); year++) {
		days -= daysInYear(year);
	}
	return year;
}

// days is the 0-based day of the year; on return it is the 0-based day of the month
int reduceDaysToMonths(time_t &days, int year) {
	int month;
	for (month = 1; month < 12 && days >= daysInMonth(month, year); month++)
		days -= daysInMonth(month, year);
	return month;
}

// Note: unlike the standard gmtime_r, tm_year is the full year, tm_mon is 1-based (1-12)
// and tm_mday is 1-based (1-31), matching IOPMCalendarStruct.

struct tm * gmtime_r(time_t timer, struct tm * timeptr)
{
	timeptr->tm_sec = timer % 60;
	timer /= 60;
	timeptr->tm_min = timer % 60;
	timer /= 60;
	timeptr->tm_hour = timer % 24;
	timer /= 24;
	
	timeptr->tm_year  = reduceDaysToYear(timer);
	timeptr->tm_mon   = reduceDaysToMonths(timer, timeptr->tm_year);
	timeptr->tm_mday  = int(timer) + 1;
	
	return (timeptr);
}
