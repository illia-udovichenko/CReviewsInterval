#include "../include/review.h"
#include <stdio.h>
#include <math.h>
#include <string.h>

// Read a single review, validate points and date ordering
bool readReview(Review *Db, size_t quantity) {
    int readValues = scanf(" %d-%d-%d %d %4096s",
                           &(Db + quantity)->date.year,
                           &(Db + quantity)->date.month,
                           &(Db + quantity)->date.day,
                           &(Db + quantity)->points,
                           (Db + quantity)->text);

    // Must read exactly 5 fields and points >= 1
    if (readValues != 5 || (Db + quantity)->points < 1)
        return false;

    // Check that dates are non-decreasing
    if (quantity > 0)
        return checkDates((Db + quantity - 1)->date.year,
                          (Db + quantity - 1)->date.month,
                          (Db + quantity - 1)->date.day,
                          (Db + quantity)->date.year,
                          (Db + quantity)->date.month,
                          (Db + quantity)->date.day);

    return checkDay((Db + quantity)->date.year,
                    (Db + quantity)->date.month,
                    (Db + quantity)->date.day);
}

// Validates input symbol and optionally adds a review
bool checkInput(Review *Db, size_t *quantity, int readValue, char symbol) {
    if (readValue != 1 ||
        (symbol != '+' && symbol != '?' && symbol != '#') ||
        (symbol == '+' && !readReview(Db, *quantity)))
        return false;

    if (symbol == '+')
        *quantity += 1; // increment review count
    return true;
}

// Helper to save Result struct
static Result saveResult(Result *result, int start, int end, int sum, int length) {
    result->startIdx = start;
    result->endIdx = end;
    result->sum = sum;
    result->length = length;
    return *result;
}

// Main algorithm to find interval closest to 'value'
Result calculateInterval(Review *Db, size_t quantity, int value) {
    int i = quantity - 1; // end index
    int j = quantity; // start index
    int sum = 0;
    int min = -1;
    Result res = {0, 0, 0, 0};

    while (i >= 0) {
        // Expand interval backward until sum >= value
        while (value > sum) {
            if (j > 0) {
                Date date = Db[--j].date;
                while (j >= 0 && sameDates(&Db[j].date, &date))
                    sum += Db[j--].points;
            } else
                return res;
            j++;
            int diff = abs(value - sum);
            int length = i - j + 1;
            // Update result if new interval closer, longer, or first found
            if (min > diff || (min == diff && res.endIdx == i && res.length < length) || min == -1) {
                min = diff;
                saveResult(&res, j, i, sum, length);
            }
        }
        if (min == 0)
            return res;

        // Shrink interval from the end
        Date date = Db[i].date;
        if (!sameDates(&date, &Db[0].date))
            while (i > 0 && sameDates(&Db[i].date, &date))
                sum -= Db[i--].points;
        else
            return res;

        int diff = abs(value - sum);
        if (min > diff && sum != 0) {
            min = diff;
            saveResult(&res, j, i, sum, i - j + 1);
        }
    }
    return res;
}

// Print interval summary: start/end date and total sum
void printInterval(Review *Db, Result result) {
    Date start = (Db + result.startIdx)->date;
    Date end = (Db + result.endIdx)->date;
    printf("%d-%02d-%02d - %d-%02d-%02d: %d\n",
           start.year, start.month, start.day,
           end.year, end.month, end.day,
           result.sum);
}

// Print all reviews within interval
void printReviews(Review *Db, Result result) {
    for (int i = result.startIdx; i <= result.endIdx; i++)
        printf("  %d: %s\n", (Db + i)->points, (Db + i)->text);
}

// Handle interval queries '?' (with reviews) and '#' (without)
bool processInterval(Review *Db, size_t quantity, char symbol) {
    if (symbol == '?' || symbol == '#') {
        int value;
        if (quantity == 0 || scanf(" %d ", &value) != 1 || value < 1)
            return false;
        Result result = calculateInterval(Db, quantity, value);
        printInterval(Db, result);
        if (symbol == '?')
            printReviews(Db, result);
    }
    return true;
}
