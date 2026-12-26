#!/bin/bash
# demo.sh : runs a full Mini Git demo for the presentation.
# Usage (from the folder that contains the minigit program):
#     bash demo.sh
# It builds a fresh test folder called "demo_project" next to it.

MG="$(pwd)/minigit"

rm -rf demo_project
mkdir demo_project
cd demo_project

step() { echo; echo "=============== $1 ==============="; }

step "1. init"
$MG init

step "2. create a file, then status (should be untracked)"
printf "line one\nline two\nline three\n" > hello.txt
$MG status

step "3. add + commit"
$MG add hello.txt
$MG status
$MG commit "first version"

step "4. edit the file, then diff"
printf "line one\nline 2 (edited)\nline three\nline four\n" > hello.txt
$MG status
$MG diff hello.txt

step "5. add + second commit"
$MG add hello.txt
$MG commit "edited hello.txt"

step "6. log"
$MG log

step "7. restore the first version"
FIRST=$($MG log | grep '^commit' | tail -1 | awk '{print $2}')
$MG restore "$FIRST" hello.txt
cat hello.txt
