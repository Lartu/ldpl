#!/bin/sh
set -eu

compiler=$(command -v "${1:-./build/ldpl-test}")
case $compiler in
    /*) ;;
    *) compiler="$PWD/$compiler" ;;
esac
test_directory=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
temporary_directory=$(mktemp -d "${TMPDIR:-/tmp}/ldpl-expressions.XXXXXX")
case $temporary_directory in
    /*) ;;
    *) temporary_directory="$PWD/$temporary_directory" ;;
esac
trap 'rm -rf "$temporary_directory"' EXIT HUP INT TERM
# The compiler writes its generated C++ in the current directory.
cd "$temporary_directory"

binary="$temporary_directory/full"
"$compiler" "$test_directory/full.ldpl" -o="$binary"
actual_output=$($binary)
expected_output='total 14
nested 11
operators 0
division 0.5
factorial 120
mutual 1
Hello, Ada!
literal text
condition
Lin 29
Bea
Lin
Jo
11 10
11 11
call 15
return error'

if [ "$actual_output" != "$expected_output" ]; then
    echo "Unexpected expression-test output" >&2
    echo "Expected:" >&2
    echo "$expected_output" >&2
    echo "Actual:" >&2
    echo "$actual_output" >&2
    exit 1
fi

module_binary="$temporary_directory/module-call"
"$compiler" "$test_directory/module-call.ldpl" -o="$module_binary"
if [ "$($module_binary)" != "12" ]; then
    echo "Returning module procedure call failed" >&2
    exit 1
fi

reject_case() {
    source_file=$1
    expected_message=$2
    diagnostic="$temporary_directory/$(basename "$source_file").err"
    if "$compiler" -r "$test_directory/$source_file" > /dev/null 2> "$diagnostic"; then
        echo "Expected $source_file to be rejected" >&2
        exit 1
    fi
    if ! grep -F "$expected_message" "$diagnostic" > /dev/null; then
        echo "Missing diagnostic for $source_file: $expected_message" >&2
        cat "$diagnostic" >&2
        exit 1
    fi
}

reject_case invalid-function-comma.ldpl "Procedure arguments must be separated by commas"
reject_case invalid-call-comma.ldpl "must be separated by commas"
reject_case invalid-return-type.ldpl "RETURN expression doesn't match"
reject_case invalid-missing-return.ldpl "must contain RETURN with a value"
reject_case invalid-reference.ldpl "must be a mutable variable"

reject_line() {
    source=$1
    line=$2
    message=$3
    diagnostic="$temporary_directory/line.err"
    if printf '%s\n' "$source" | "$compiler" -c -r > /dev/null 2> "$diagnostic"; then
        echo "Expected a syntax error on line $line" >&2
        exit 1
    fi
    if ! grep -F "standard input:$line" "$diagnostic" > /dev/null ||
       ! grep -F "$message" "$diagnostic" > /dev/null; then
        echo "Expected '$message' on line $line:" >&2
        cat "$diagnostic" >&2
        exit 1
    fi
}

reject_line '-- PROCEDURE --
PRINT "A good line"
PRINT "An unfinished string' 3 'Add a closing double quote'

reject_line '-- PROCEDURE --
SUB GREET
PARAMETERS:
name IS "An unfinished string' 4 'Add a closing double quote'

reject_line '-- PROCEDURE --
PRINT "An unknown escape \q"' 2 'Unknown escape sequence \q'

reject_line '-- PROCEDURE --
PRINT "A trailing backslash \' 2 'Missing character after the backslash'

echo "Expressions and returning procedure tests passed."
