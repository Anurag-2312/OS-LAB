#!/bin/bash
# Script to convert all other shell scripts to Unix format

for script in *.sh; do
  if [ -f "$script" ]; then
    echo "Converting $script to Unix format..."
    dos2unix "$script"
  fi
done
echo "Conversion completed."