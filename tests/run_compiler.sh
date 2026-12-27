#!/bin/sh
# makes an executable file from every program in tests and compares what it
# prints with the .expected file, the same as run.sh does for the interpreter
# usage: tests/run_compiler.sh [part of a path, for example loops]

cd "$(dirname "$0")/.." || exit 1

# called by the script itself for only one program
if [ "$1" = "--one" ]; then
    program=$2
    name=${program%.txt}
    output=build/compiled/$name
    mkdir -p "$(dirname "$output")"
    input=/dev/null
    if [ -f "$name.input" ]; then
        input=$name.input
    fi

    # a program which does not stop is killed after 10 seconds
    actual=$(rm -f "$output"
        ./build/yox47 -c "$program" "$output" 2>&1 &&
            perl -e 'alarm 10; exec @ARGV' "$output" < "$input" 2>&1
        echo "[exit $?]")
    expected=$(cat "$name.expected")
    if [ "$actual" = "$expected" ]; then
        echo "PASSED $program"
    elif echo "$actual" | grep -q ' yet at row '; then
        echo "SKIPPED $program: $(echo "$actual" | head -1)"
    else
        printf 'FAILED %s\n--- expected\n%s\n--- actual\n%s\n\n' \
            "$program" "$expected" "$actual"
    fi
    exit 0
fi

mkdir -p build/tests build/compiled
# a few programs at the same time because making a file is slow
find tests -path "*$1*.txt" | sort |
    xargs -P 6 -n 1 ./tests/run_compiler.sh --one > build/compiled/results
grep -v -e '^PASSED ' -e '^SKIPPED ' build/compiled/results

passed=$(grep -c '^PASSED ' build/compiled/results)
skipped=$(grep -c '^SKIPPED ' build/compiled/results)
failed=$(grep -c '^FAILED ' build/compiled/results)
echo "$passed passed, $skipped not supported yet, $failed failed"
[ "$failed" -eq 0 ] && [ "$passed" -gt 0 ]
