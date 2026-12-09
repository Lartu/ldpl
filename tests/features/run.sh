#!/bin/sh
set -eu

compiler=$(command -v "${1:-./build/ldpl-test}")
case $compiler in
    /*) ;;
    *) compiler="$PWD/$compiler" ;;
esac
test_directory=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
temporary_directory=$(mktemp -d "${TMPDIR:-/tmp}/ldpl-features.XXXXXX")
case $temporary_directory in
    /*) ;;
    *) temporary_directory="$PWD/$temporary_directory" ;;
esac
trap 'rm -rf "$temporary_directory"' EXIT HUP INT TERM
# The compiler writes its generated C++ in the current directory.
cd "$temporary_directory"

binary="$temporary_directory/all-features"
"$compiler" "$test_directory/all-features.ldpl" -o="$binary"
actual_output=$($binary)
expected_output='module initialization
LDPL 42
solved 43
constant argument 42
module 7 7
caught 1
cleared 0
reraised 1 nested
recovering first
caught nested read 1
finished recovery 0
found 1
3 2 1 
apple zebra
item 0
remaining 0'

if [ "$actual_output" != "$expected_output" ]; then
    echo "Unexpected feature-test output" >&2
    echo "Expected:" >&2
    echo "$expected_output" >&2
    echo "Actual:" >&2
    echo "$actual_output" >&2
    exit 1
fi

alternate_binary="$temporary_directory/alternate-import"
"$compiler" "$test_directory/alternate-import.ldpl" -o="$alternate_binary"
alternate_output=$($alternate_binary)
if [ "$alternate_output" != "module initialization
7" ]; then
    echo "Alternate module import syntax failed" >&2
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
        exit 1
    fi
}

reject_case invalid-constant.ldpl 'Cannot modify CONSTANT "LIMIT"'
reject_case invalid-module-constant.ldpl 'Cannot modify CONSTANT "UTIL:LIMIT"'
reject_case invalid-sort.ldpl "SORT supports only LIST OF NUMBER and LIST OF TEXT"
reject_case invalid-try.ldpl "a TRY block was not terminated"

reject_command_line() {
    expected_message=$1
    shift
    output="$temporary_directory/options.out"
    diagnostic="$temporary_directory/options.err"
    if "$compiler" "$@" > "$output" 2> "$diagnostic"; then
        echo "Expected the compiler to reject these arguments: $*" >&2
        exit 1
    fi
    if [ -s "$output" ] || ! grep -F "$expected_message" "$diagnostic" > /dev/null; then
        echo "Missing command-line error: $expected_message" >&2
        cat "$output" "$diagnostic" >&2
        exit 1
    fi
}

reject_command_line "Run 'ldpl --help' to see the available options." --hlep
reject_command_line "Try 'ldpl hello.ldpl'"
reject_command_line "like -o=hello." -o
reject_command_line "like -o=hello." -o= "$test_directory/all-features.ldpl"
reject_command_line "like -i=helper.ldpl." -i=
reject_command_line "like -f=-O2." -f=
"$compiler" --help > "$temporary_directory/help.out"
grep -F 'Options:' "$temporary_directory/help.out" > /dev/null

mkdir 'a.b'
printf '%s\n' 'PROCEDURE' 'PRINT "Hello, Ludiplis!"' > "a.b/today's greeting.v2.ldpl"
"$compiler" "./a.b/today's greeting.v2.ldpl"
test "$("./a.b/today's greeting.v2-bin")" = 'Hello, Ludiplis!'
"$compiler" "./a.b/today's greeting.v2.ldpl" "-o=./a.b/another greeting"
test "$("./a.b/another greeting")" = 'Hello, Ludiplis!'

newline_binary="$temporary_directory/newline"
printf '%s\n' 'PROCEDURE' 'DISPLAY "one" CRLF "two" LF' |
    "$compiler" -c -o="$newline_binary"
"$newline_binary" > "$temporary_directory/newline.actual"
printf 'one\r\ntwo\n' > "$temporary_directory/newline.expected"
cmp "$temporary_directory/newline.expected" "$temporary_directory/newline.actual"

quote_source="$temporary_directory/quotes.ldpl"
quote_binary="$temporary_directory/quotes"
printf '%b\r\n' '-- DATA --' 'message\tIS TEXT' '-- PROCEDURE --' \
    'TRY' '    IN message STORE QUOTE' '\tOne\t"two"  ' \
    'Three\rFour' '\tend\tquote' '    PRINT "[" message "]"' \
    'ON ERROR' '    PRINT "unexpected error"' 'END TRY' \
    'IN message STORE TRIMMED QUOTE' '\tFive\tSix\t ' 'END QUOTE' \
    'PRINT "[" message "]"' 'IN message STORE QUOTE' 'END QUOTE' \
    'PRINT "[" message "]"' > "$quote_source"
printf '[\tOne\t"two"  \nThree\rFour]\n[Five\tSix]\n[]\n' > "$temporary_directory/quotes.expected"
"$compiler" "$quote_source" -o="$quote_binary"
"$quote_binary" > "$temporary_directory/quotes.actual"
cmp "$temporary_directory/quotes.expected" "$temporary_directory/quotes.actual"
"$compiler" -c -o="$quote_binary" < "$quote_source"
"$quote_binary" > "$temporary_directory/quotes.actual"
cmp "$temporary_directory/quotes.expected" "$temporary_directory/quotes.actual"

input_binary="$temporary_directory/accept-input"
"$compiler" "$test_directory/accept-input.ldpl" -o="$input_binary"
actual_output=$(printf '%s\n' '12 apples' '1e999' ' 3.5 ' '' | "$input_binary")
expected_output='Please enter a number: Please enter a number: number 3.5 0
text [] 0
end of input 1
number kept 3.5'
if [ "$actual_output" != "$expected_output" ]; then
    echo "Unexpected ACCEPT output:" >&2
    printf '%s\n' "$actual_output" >&2
    exit 1
fi

actual_output=$("$input_binary" < /dev/null)
expected_output='number 7 1
text [waiting] 1
end of input 1
number kept 7'
if [ "$actual_output" != "$expected_output" ]; then
    echo "Unexpected ACCEPT output with empty input:" >&2
    printf '%s\n' "$actual_output" >&2
    exit 1
fi

actual_output=$(printf '3.5\r\nAda\r\n' | "$input_binary")
expected_output='number 3.5 0
text [Ada] 0
end of input 1
number kept 3.5'
if [ "$actual_output" != "$expected_output" ]; then
    echo "Unexpected ACCEPT output with CRLF input:" >&2
    printf '%s\n' "$actual_output" >&2
    exit 1
fi

actual_output=$(printf '3.5\nAda\r' | "$input_binary")
expected_output=$(printf 'number 3.5 0\ntext [Ada\r] 0\nend of input 1\nnumber kept 3.5')
test "$actual_output" = "$expected_output"

eof_binary="$temporary_directory/accept-until-eof"
printf '%s\n' 'DATA:' '    input IS TEXT' 'PROCEDURE' \
    '    ACCEPT input UNTIL EOF' '    DISPLAY input' |
    "$compiler" -c -o="$eof_binary"

check_accept_until_eof() {
    printf '%b' "$1" > "$temporary_directory/eof.input"
    "$eof_binary" < "$temporary_directory/eof.input" > "$temporary_directory/eof.actual"
    cmp "$temporary_directory/eof.input" "$temporary_directory/eof.actual"
}

check_accept_until_eof '\nHello\r\n\n你好\n\n'
check_accept_until_eof 'Hello\n你好'
check_accept_until_eof ''

file_binary="$temporary_directory/file-recovery"
"$compiler" "$test_directory/file-recovery.ldpl" -o="$file_binary"
file_directory="$temporary_directory/file-test"
mkdir "$file_directory"
actual_output=$("$file_binary" "$file_directory")
expected_output='caught write 1
caught append 1
write 0
append 0
hello, Ludiplis!
caught load 1 []
empty file 0 []'
if [ "$actual_output" != "$expected_output" ]; then
    echo "Unexpected file recovery output:" >&2
    printf '%s\n' "$actual_output" >&2
    exit 1
fi

if [ -c /dev/full ]; then
    actual_output=$("$file_binary" "$file_directory" /dev/full)
    if [ "$actual_output" != "caught buffered write 2
$expected_output" ]; then
        echo "Expected the buffered write failure to be reported:" >&2
        printf '%s\n' "$actual_output" >&2
        exit 1
    fi
fi

test_home="$temporary_directory/home with spaces "
mkdir "$test_home"
cat > "$test_home/file~paths.ldpl" <<'LDPL'
-- DATA --
contents IS TEXT

-- PROCEDURE --
WRITE "Hello" TO FILE "~/notes~today.txt"
APPEND ", Ludiplis!" TO FILE "~/notes~today.txt"
IN contents LOAD FILE "~/notes~today.txt"
PRINT contents
WRITE "Spare copy" TO FILE "backup~notes.txt"
LDPL

paths_binary="$temporary_directory/file-paths"
HOME="$test_home" "$compiler" '~/file~paths.ldpl' -o="$paths_binary"
actual_output=$(HOME="$test_home" "$paths_binary")
test "$actual_output" = 'Hello, Ludiplis!'
test "$(cat "$test_home/notes~today.txt")" = 'Hello, Ludiplis!'
test "$(cat 'backup~notes.txt')" = 'Spare copy'

module_dir="$temporary_directory/module paths"
mkdir "$module_dir"
printf '%s\n' 'PROCEDURE' 'PRINT "absolute module"' > "$module_dir/absolute.ldpl"
printf '%s\n' 'PROCEDURE' 'PRINT "home module"' > "$test_home/home.ldpl"
printf '%s\n' 'PROCEDURE' 'PRINT "included file"' > "$module_dir/included.ldpl"
printf '%s\n' 'void LDPL_PATH_TEST() { cout << "C++ extension" << endl; }' > "$module_dir/helper.cpp"
cat > "$module_dir/main.ldpl" <<LDPL
IMPORT ABSOLUTE FROM "$module_dir/absolute.ldpl"
IMPORT "~/home.ldpl" AS LOCAL-HOME
INCLUDE "$module_dir/included.ldpl"
EXTENSION "$module_dir/helper.cpp"
PROCEDURE
CALL EXTERNAL ldpl_path_test
PRINT "main file"
LDPL

modules_binary="$temporary_directory/module-paths"
HOME="$test_home" "$compiler" "$module_dir/main.ldpl" -o="$modules_binary"
actual_output=$("$modules_binary")
expected_output='absolute module
home module
included file
C++ extension
main file'
if [ "$actual_output" != "$expected_output" ]; then
    echo "Unexpected module path test output:" >&2
    printf '%s\n' "$actual_output" >&2
    exit 1
fi

replace_binary="$temporary_directory/replace-text"
"$compiler" "$test_directory/replace-text.ldpl" -o="$replace_binary"
actual_output=$("$replace_binary")
expected_output='x x
unchanged
[]
Xab
tea
你好，LDPL'
if [ "$actual_output" != "$expected_output" ]; then
    echo "Unexpected REPLACE output:" >&2
    printf '%s\n' "$actual_output" >&2
    exit 1
fi

substring_binary="$temporary_directory/substring"
"$compiler" "$test_directory/substring.ldpl" -o="$substring_binary"
actual_output=$("$substring_binary")
expected_output='ello
[]
[]
[]
好
hel
[]
[]
lo'
if [ "$actual_output" != "$expected_output" ]; then
    echo "Unexpected SUBSTRING output:" >&2
    printf '%s\n' "$actual_output" >&2
    exit 1
fi

text_index_binary="$temporary_directory/text-index"
"$compiler" "$test_directory/text-index.ldpl" -o="$text_index_binary"
check_text_index() {
    printf '%b' "$1" | "$text_index_binary" > "$temporary_directory/text-index.actual"
    printf '%b' "$2" > "$temporary_directory/text-index.expected"
    cmp "$temporary_directory/text-index.expected" "$temporary_directory/text-index.actual"
}

check_text_index 'e\0314\0201你🦕' '3\ne\0314\0201\n你\n🦕\n'
check_text_index '\0314\0201a' '2\n\0314\0201\na\n'
check_text_index 'a\0377你\0360\0237' '5\na\n\0377\n你\n\0360\n\0237\n'
check_text_index '\0377\0314\0201' '2\n\0377\n\0314\0201\n'

character_binary="$temporary_directory/character-at"
"$compiler" "$test_directory/character-at.ldpl" -o="$character_binary"
actual_output=$("$character_binary")
expected_output='好 0
past end [] 1
negative [] 1
large [] 1
empty [] 1
first 你 0'
if [ "$actual_output" != "$expected_output" ]; then
    echo "Unexpected GET CHARACTER AT output:" >&2
    printf '%s\n' "$actual_output" >&2
    exit 1
fi

reject_old_spelling() {
    statement=$1
    replacement=$2
    diagnostic="$temporary_directory/destination-first.err"
    if printf '%s\n' 'PROCEDURE' "$statement" |
        "$compiler" -c -r > /dev/null 2> "$diagnostic"; then
        echo "Expected the compiler to reject: $statement" >&2
        exit 1
    fi
    if ! grep -F "$replacement" "$diagnostic" > /dev/null; then
        echo "Expected this suggestion: $replacement" >&2
        cat "$diagnostic" >&2
        exit 1
    fi
}

reject_old_spelling 'ADD 1 AND 2 IN total' 'Write: IN TOTAL ADD 1 AND 2'
reject_old_spelling 'STORE "plain text" IN greeting' 'Write: IN GREETING STORE "plain text"'
reject_old_spelling 'COPY guests TO backup' 'Write: IN BACKUP COPY GUESTS'
reject_old_spelling 'FIND "cat" IN animals INTO pos' 'Write: IN POS FIND "cat" IN ANIMALS'
reject_old_spelling 'JOIN first AND last IN name' 'Write: IN NAME JOIN FIRST LAST'
reject_old_spelling 'IN name JOIN first AND last' 'Write: IN NAME JOIN FIRST LAST'
reject_old_spelling 'GET YEAR IN year' 'Write: IN YEAR GET YEAR'
reject_old_spelling 'STORE TRIMMED QUOTE IN message' 'Write: IN MESSAGE STORE TRIMMED QUOTE'
reject_old_spelling 'EXECUTE "pwd" AND STORE OUTPUT IN text' 'Write: IN TEXT EXECUTE AND STORE OUTPUT OF "pwd"'

ascii_binary="$temporary_directory/character-code"
"$compiler" "$test_directory/character-code.ldpl" -o="$ascii_binary"
actual_output=$(printf '\377' | "$ascii_binary")
expected_output='65 0
-1 1
-1 1
-1 1
0 0
-1 1'
if [ "$actual_output" != "$expected_output" ]; then
    echo "Unexpected GET CHARACTER CODE output:" >&2
    printf '%s\n' "$actual_output" >&2
    exit 1
fi

search_binary="$temporary_directory/text-search"
"$compiler" "$test_directory/text-search.ldpl" -o="$search_binary"
actual_output=$("$search_binary")
expected_output='2
1
-1
0
3
1
0
[]
[茶]
[]
[]
你 🦕
0'
if [ "$actual_output" != "$expected_output" ]; then
    echo "Unexpected text search output:" >&2
    printf '%s\n' "$actual_output" >&2
    exit 1
fi

text_binary="$temporary_directory/text-cleanup"
"$compiler" "$test_directory/text-cleanup.ldpl" -o="$text_binary"
actual_output=$("$text_binary")
expected_output='[Café 你好 Z]
[]
[]
CAFé 你好 Z
cafÉ 你好 z'
if [ "$actual_output" != "$expected_output" ]; then
    echo "Unexpected TRIM or CONVERT output:" >&2
    printf '%s\n' "$actual_output" >&2
    exit 1
fi

destination_binary="$temporary_directory/destination-first"
"$compiler" "$test_directory/destination-first.ldpl" -o="$destination_binary"
actual_output=$("$destination_binary")
expected_output='8 5
3 15 5 1
hello, Ada!
1
2 6
SUB example RETURNS TEXT
SUB example RETURNS TEXT
0 OK
clock works
-15.5
0
0
0
0
number found'
if [ "$actual_output" != "$expected_output" ]; then
    echo "Unexpected destination-first output:" >&2
    printf '%s\n' "$actual_output" >&2
    exit 1
fi

echo "Constants, error handling, modules, and collection tests passed."
