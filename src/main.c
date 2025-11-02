#include "../include/review.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    // Initial dynamic array for reviews
    size_t quantity = 0;
    size_t capacity = 10;
    Review *Db = (Review *) calloc(capacity, sizeof(Review));

    printf("Review:\n");

    int readValue;
    char symbol;

    // Read input until EOF
    while ((readValue = scanf(" %c ", &symbol)) != EOF) {
        // Process input: either add review or query interval
        if (!checkInput(Db, &quantity, readValue, symbol) ||
            !processInterval(Db, quantity, symbol)) {
            printf("Invalid input.\n");
            free(Db);
            return 1;
        }
        // Expand array if needed
        if (quantity == capacity) {
            capacity *= 2;
            Db = (Review *) realloc(Db, capacity * sizeof(Review));
        }
    }

    free(Db);
    return 0;
}
