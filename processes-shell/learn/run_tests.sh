#!/bin/sh
W="$(pwd)/wish"
fail=0

check() {   # check NAME EXPECTED ACTUAL
    if [ "$2" = "$3" ]; then
        echo "ok   $1"
    else
        echo "FAIL $1: expected [$2] got [$3]"
        fail=1
    fi
}

cd "$(mktemp -d)" || exit 1     # work in a throwaway folder

printf 'x\n' > b
"$W" b
check "exits 0 at end of file" "0" "$?"

printf '> x' > b
check "no command" "An error has occurred" "$("$W" b 2>&1)"

printf 'echo hi\n' > b
check 'simple command' 'hi' "$("$W" b)"

printf 'unknowncmd\n' > b
check 'print error when unknown cmd is called' "An error has occurred" "$("$W" b 2>&1)"

printf 'echo hi > out\n' > b
"$W" b
check "redirects stdout" "hi" "$(cat out)"

printf 'ls /nonexistent > out\n' > b
"$W" b
check "redirects stderr too" "yes" "$([ -s out ] && echo yes || echo no)"

printf 'echo hello > out.file\n' > b
"$W" b
check 'redirect to file' "hello" "$(cat out.file)" 

printf 'sleep 1 & sleep 1 & sleep 1\n' > b
start=$(date +%s); "$W" b; end=$(date +%s)
check "runs commands in parallel" "fast" "$([ $((end - start)) -lt 3 ] && echo fast || echo slow)"

check "interactive mode shows the prompt" \
      "$(printf 'wish> hi\nwish> ')" \
      "$(printf 'echo hi\n' | "$W")"

printf 'exit\necho no\n' > b
check "exit stops the shell" "" "$("$W" b)"

printf 'cd\n' > b
check "cd with no arguments is an error" "An error has occurred" "$("$W" b 2>&1)"

mkdir sub
printf 'cd sub\npwd > out\n' > b
"$W" b
check "cd changes directory" "sub" "$(basename "$(cat sub/out)")"

printf 'path\ncd sub\n' > b
check "cd still works with empty path" "" "$("$W" b 2>&1)"

printf 'path\nexit\necho no\n' > b
check "exit still works with empty path" "" "$("$W" b 2>&1)"

printf 'path\nls\n' > b
check "empty path runs nothing" "An error has occurred" "$("$W" b 2>&1)"

printf 'path /nonexistent\necho hi\n' > b
check "path replaces the old path" "An error has occurred" "$("$W" b 2>&1)"

mkdir mybin
cp /bin/echo mybin/myecho
printf "path $(pwd)/mybin\nmyecho hi\n" > b
check "path finds programs in a new directory" "hi" "$("$W" b)"

"$W" a b </dev/null 2>/dev/null
check "too many arguments exits 1" "1" "$?"

check "too many arguments prints the error" \
      "An error has occurred" \
      "$("$W" a b </dev/null 2>&1)"

"$W" nosuchfile </dev/null 2>/dev/null
check "missing batch file exits 1" "1" "$?"

check "missing batch file prints the error" \
      "An error has occurred" \
      "$("$W" nosuchfile </dev/null 2>&1)"

exit $fail