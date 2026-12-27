#!/bin/sh
# runs every program in tests and compares what it prints with the
# .expected file next to it, a .input file is the console input if there is one
# usage: tests/run.sh [part of a path, for example arrays]

cd "$(dirname "$0")/.." || exit 1
mkdir -p build/tests

passed=0
failed=0
for program in $(find tests -path "*$1*.txt" | sort); do
    name=${program%.txt}
    input=/dev/null
    if [ -f "$name.input" ]; then
        input=$name.input
    fi

    # a program which does not stop is killed after 10 seconds
    actual=$(perl -e 'alarm 10; exec @ARGV' ./build/yox47 "$program" < "$input" 2>&1
        echo "[exit $?]")
    expected=$(cat "$name.expected")
    if [ "$actual" = "$expected" ]; then
        passed=$((passed + 1))
    else
        failed=$((failed + 1))
        printf 'FAILED %s\n--- expected\n%s\n--- actual\n%s\n\n' \
            "$program" "$expected" "$actual"
    fi
done

echo "$passed passed, $failed failed"
[ "$failed" -eq 0 ] && [ "$passed" -gt 0 ]
