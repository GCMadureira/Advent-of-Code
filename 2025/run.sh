#!/bin/bash

set -euo pipefail

if (($# != 2)); then
    echo Usage: run.sh \<problem_num\> \<part_num\>
    exit 1
fi

PROBLEM=$1
PART=$2
if [[ $PROBLEM -le 0 || $PROBLEM -gt 12 || $PART -le 0 || $PART -gt 2 ]]; then
    echo Problem number must be in [1, 12], and the part numebr should be 1 or 2.
    exit 1
fi

FILE_NAME=day${PROBLEM}/day${PROBLEM}_part${PART}
mkdir -p out/
cp -rf day${PROBLEM}/day${PROBLEM}.txt ./out

if [ -f ${FILE_NAME}.cpp ]; then
    g++ -O3 -o out/out ${FILE_NAME}.cpp
    cd out
    ./out
elif [ -f ${FILE_NAME}.rs ]; then
    rustc -O -o out/out ${FILE_NAME}.rs
    cd out
    ./out
else
    echo Source code file for problem ${PROBLEM} and part ${PART}.
fi