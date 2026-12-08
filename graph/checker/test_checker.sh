#!/bin/bash
# Tests the checker on the sample with a correct output and many deliberately wrong outputs.
cd "$(dirname "$0")"
make -s checker.exe
IN=../public/examples/01.in
T=$(mktemp -d)
SEC=D3764jJdnPpT5ImTirs1ZTu6xjo5WPcU
body=$(sed 1,2d ../tests/00-01.out 2>/dev/null || true)
[ -n "$body" ] || body=$(cat ../public/examples/01.out)
pass=0; failc=0
check() { # name expected_score file
  got=$(./checker.exe $IN /dev/null "$3" 2>$T/err)
  if [ "$got" == "$2" ]; then pass=$((pass+1)); printf "ok   %-28s score=%s  (%s)\n" "$1" "$got" "$(head -2 $T/err | tr '\n' ' ')";
  else failc=$((failc+1)); printf "FAIL %-28s expected=%s got=%s\n" "$1" "$2" "$got"; fi
}
printf "%s\nOK\n%s\n" $SEC "$body" > $T/good;                        check correct 1 $T/good
printf "%s\nOK\n%s\n" $SEC "$(echo "$body" | sed '1s/0 1 0 1 1/0 1 1 1 1/;3s/0 0 0 1 0/1 0 0 1 0/')" > $T/w1; check "valid-but-wrong graph" 0 $T/w1
printf "%s\nOK\n%s\n" $SEC "$(echo "$body" | sed '1s/0 1 0 1 1/0 1 1 1 1/')" > $T/w2; check "not symmetric" 0 $T/w2
printf "%s\nOK\n%s\n" $SEC "$(echo "$body" | sed '1s/^0/1/')" > $T/w3;         check "diagonal not zero" 0 $T/w3
printf "%s\nOK\n%s\n" $SEC "$(echo "$body" | sed '1s/^0 1/0 2/')" > $T/w4;      check "value 2" 0 $T/w4
printf "%s\nOK\n%s\n" $SEC "$(echo "$body" | head -n 7)" > $T/w5;              check "truncated" 0 $T/w5
printf "%s\nOK\n%s\n0\n" $SEC "$body" > $T/w6;                                 check "extra token" 0 $T/w6
printf "OK\n%s\n" "$body" > $T/w7;                                             check "missing secret" 0 $T/w7
printf "%s\nWA\nInvalid return value\n" $SEC > $T/w8;                          check "grader reported WA" 0 $T/w8
printf "garbage\n%s\nOK\n%s\n" $SEC "$body" > $T/w9;                           check "contestant printed first" 0 $T/w9
: > $T/w10;                                                                    check "empty output" 0 $T/w10
printf "%s\nOK\n%s\n" $SEC "$(echo "$body" | sed 's/1/x/')" > $T/w11;          check "non-numeric token" 0 $T/w11
printf "%s\nOK\n%s\n" $SEC "$(echo "$body" | tr '\n' ' ')" > $T/good2;         check "correct, other whitespace" 1 $T/good2
rm -rf $T
echo "passed $pass, failed $failc"
[ $failc -eq 0 ]
