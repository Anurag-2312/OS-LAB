#!/bin/bash
echo "Enter a string:"
read str

reversed=""
length=$(echo -n "$str" | wc -c)

for i in $(seq $length -1 1); do
  reversed=$reversed$(echo "$str" | cut -c $i)
done

if [ "$str" = "$reversed" ]; then
  echo "It is a palindrome."
else
  echo "It is not a palindrome."
fi