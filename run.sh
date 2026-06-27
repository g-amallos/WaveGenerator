#!/bin/bash

clear
echo "Building the project..."

output=$(make 2>&1)
status=$?

if [ $status -eq 0 ]; then
    echo "Build succeeded!"
else
    echo "Build failed. Errors:"
    echo "$output"
fi

./wavgen generate export.mwv test.wav -ui -pb