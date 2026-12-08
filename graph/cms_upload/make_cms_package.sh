#!/bin/bash
# Builds everything in cms_upload/ from the TPS task (run `tps gen` first).
set -euo pipefail
cd "$(dirname "$0")"
TASK=..
rm -rf attachments managers tests.zip checker checker.cpp statement.pdf statement-fa.pdf
mkdir -p attachments managers
# statements
cp $TASK/statement/statement-en.pdf statement.pdf
cp $TASK/statement/statement-fa.pdf statement-fa.pdf
# tests: flat zip, NN-MM.in / NN-MM.out (NN = subtask where the test is defined)
tmp=$(mktemp -d)
cp $TASK/tests/*.in $TASK/tests/*.out "$tmp"/
(cd "$tmp" && zip -q -9 tests.zip *.in *.out)
mv "$tmp/tests.zip" .
rm -rf "$tmp"
# checker: static binary + source
cp $TASK/checker/checker.cpp checker.cpp
g++ -O2 -static -std=gnu++17 -o checker checker.cpp
chmod +x checker
# managers (judge-side grader, contains the output secret)
cp $TASK/grader/cpp/grader.cpp $TASK/grader/cpp/graph.h managers/
# attachments for contestants (public grader without secrets)
cp $TASK/public/cpp/grader.cpp $TASK/public/cpp/graph.h $TASK/public/cpp/graph.cpp $TASK/public/cpp/compile_cpp.sh $TASK/public/cpp/run_cpp.sh attachments/
cp $TASK/public/examples/01.in attachments/sample-01.in
cp $TASK/public/examples/01.out attachments/sample-01.out
(cd attachments && rm -f graph.zip && zip -q graph.zip grader.cpp graph.h graph.cpp compile_cpp.sh run_cpp.sh sample-01.in sample-01.out)
python3 verify_score_type.py
echo "package ready"
