#ifndef REVIEW_H
#define REVIEW_H

#include "utils.h"
#include <stdlib.h>

// ---- Review ----
// Represents one customer review with date, points, and text
typedef struct {
    Date date;
    int points;
    char text[4097];
} Review;

// ---- Result ----
// Stores best interval search result
typedef struct {
    int sum;      // total points in interval
    int startIdx; // index of first review in interval
    int endIdx;   // index of last review in interval
    int length;   // number of days/reviews in interval
} Result;

// ---- Core functions ----
bool readReview(Review *Db, size_t quantity);
// Reads one review from stdin, checks date and points validity

bool checkInput(Review *Db, size_t *quantity, int readValue, char symbol);
// Checks if input symbol is valid and calls readReview if needed

Result calculateInterval(Review *Db, size_t quantity, int value);
// Finds interval with sum closest to 'value'

bool processInterval(Review *Db, size_t quantity, char symbol);
// Handles '?' and '#' interval queries

void printInterval(Review *Db, Result result);
// Prints the start and end dates and sum of an interval

void printReviews(Review *Db, Result result);
// Prints all reviews within a given interval

#endif // REVIEW_H
