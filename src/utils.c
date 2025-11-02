#include "../include/utils.h"

// Days per month arrays
const int nonleapDaysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
const int leapDaysInMonth[] = {0, 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

// Determine if a year is leap year using Gregorian rules
bool leapYear(int y) {
    if (y % 4000 == 0) return false;
    if (y % 400 == 0) return true;
    if (y % 100 == 0) return false;
    if (y % 4 == 0) return true;
    return false;
}

// Check if day/month/year is valid
bool checkDay(int year, int month, int day) {
    if (month < 1 || month > 12 || day < 1 || year < 0)
        return false;
    int leap = leapYear(year);
    return leap ? day <= leapDaysInMonth[month] : day <= nonleapDaysInMonth[month];
}

// Check that second date is not earlier than first
bool checkDates(int y1, int m1, int d1, int y2, int m2, int d2) {
    if (!checkDay(y2, m2, d2))
        return false;
    if (y1 > y2 || (y1 == y2 && m1 > m2) || (y1 == y2 && m1 == m2 && d1 > d2))
        return false;
    return true;
}

// Compare if two dates are the same
bool sameDates(const Date *a, const Date *b) {
    return a->year == b->year && a->month == b->month && a->day == b->day;
}
