#!/bin/bash
if [ $# -lt 2 ] || [ $# -gt 8 ]; then
  echo "Enter at least 2 to 8 integer numbers."
  exit 1
fi

a=$1
b=$2

if [ $((a % b)) -eq 0 ]; then
  result=$((a / b))
elif [ $((a % b)) -ne 0 ] && [ $((b % 5)) -eq 0 ]; then
  result=$((a * b))
elif [ $a -gt $b ]; then
  result=$((a - b))
else
  result=$((a + b))
fi

echo "Result: $result"