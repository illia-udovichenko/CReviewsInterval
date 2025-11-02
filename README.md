# Reviews Interval Finder

This C project helps analyze e-shop customer reviews and find a contiguous interval of days where the sum of ratings is closest to a given target value. 

## Features
- Add new reviews with date, rating, and text.
- Query intervals with `? <target>` (detailed output) or `# <target>` (summary only).
- Handles multiple reviews per day.
- Detects invalid inputs and prints `Invalid input.`.
- Supports leap years and validates Gregorian calendar dates.

## Build
Requires GCC supporting C17.

```bash
make
````

This will produce the executable `reviews`.

## Run

Input reviews and queries interactively or via a file:

```bash
./reviews < input.txt
```
### Example input

```
+ 2000-02-29 10 Review_#1
+ 2004-02-29 10 Review_#2
+ 2020-02-29 10 Review_#3
? 20
+ 2023-02-28 10 Review_#4
? 20
+ 2023-02-29 10 Review
```

### Example output

```
Review:
2004-02-29 - 2020-02-29: 20
  10: Review_#2
  10: Review_#3
2020-02-29 - 2023-02-28: 20
  10: Review_#3
  10: Review_#4
Invalid input.
```

## Testing

Tests are stored in the `tests/` folder as `.in` (input) and `.out` (expected output).

```bash
make test
```

The script will compare program output to expected results.

## Notes

* The program requires at least one review to answer a query.
* Intervals include all reviews from the first and last day.