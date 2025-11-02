#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>

// ---- Date utilities ----
typedef struct {
    int year, month, day;
} Date;

bool leapYear(int year); // Checks if a year is a leap year
bool checkDay(int year, int month, int day); // Validates day/month/year
bool checkDates(int y1, int m1, int d1, int y2, int m2, int d2); // Checks order of dates
bool sameDates(const Date *a, const Date *b); // Compares two dates

#endif // UTILS_H
