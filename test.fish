#!/usr/bin/env fish

clear

echo "=== Building with make ==="
make
if make
    echo "BUILD: SUCCESS"
else
    echo "BUILD: FAILED"
    exit 1
end

echo ""
echo "=== Running steelsim with id 7472341 ==="
./steelsim -id 7472341 -n 100 -o report.txt
set run_status $status

echo ""
echo "=== Run command output above ==="
echo "RUN STATUS: $run_status"

if test $run_status -ne 0
    echo "RUN: FAILED (exit code $run_status)"
    exit 1
end
echo "RUN: SUCCESS"


# Its really annoying the example in the assignemnt doc isnt an accurate example based on student id 1234567 \
    # Compared report.txt to 6 different AI implemented solution with 5 different AI models
    # (grok 4.1, gpt5.4 codex, minimax m2.5, Nemotron 3 super, sonnet 4.5).
    # All model's solutions matched my solutuion so reasonable level of accuracy can be assumed

echo ""
echo "=== Comparing report.txt with example.txt ==="
if test -f example.txt
    diff report.txt example.txt
    set diff_status $status
    if test $diff_status -eq 0
        echo "DIFF: MATCH"
    else
        echo "DIFF: MISMATCH"
    end
else
    echo "example.txt not found - skipping diff"
end

echo ""
echo "=== Done ==="