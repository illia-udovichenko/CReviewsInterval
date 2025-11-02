#!/bin/bash
# Automated test runner for reviews project
# Usage: ./run_tests.sh

PROGRAM=../reviews   # path to compiled executable
TESTDIR=.
TMPFILE=tmp_output.txt

echo "=== Running automated tests ==="

for infile in $TESTDIR/*.in; do
    testname=$(basename "$infile" .in)
    expected="$TESTDIR/$testname.out"

    # Run program
    cat "$infile" | "$PROGRAM" > "$TMPFILE" 2>&1

    # Compare outputs (ignoring line endings)
    if diff -u --strip-trailing-cr "$expected" "$TMPFILE" > diff.txt; then
        echo -e "\033[32m✅ $testname passed\033[0m"
    else
        echo -e "\033[31m❌ $testname FAILED\033[0m"
        echo "Diff:"
        cat diff.txt
    fi
done

# Cleanup
rm -f "$TMPFILE" diff.txt
