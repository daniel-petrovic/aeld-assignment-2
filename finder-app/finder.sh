#!/bin/sh

if [ "$#" -ne 2 ] || [ ! -d "$1" ]; then
    echo "Usage: $0 <directory> <search string>" >&2
    exit 1
fi

FILE_COUNT=$(find "$1" -type f | wc -l)
MATCH_COUNT=$(grep -r -h -- "$2" "$1" | wc -l)

echo "The number of files are ${FILE_COUNT} and the number of matching lines are ${MATCH_COUNT}"
