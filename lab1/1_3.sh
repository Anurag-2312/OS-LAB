current_date=$(date "+%a %b %d %H:%M:%S %Z %Y")
day=$(echo $current_date | awk '{print $3}')
month=$(echo $current_date | awk '{print $2}')
year=$(echo $current_date | awk '{print $7}')
time=$(echo $current_date | awk '{print $4}' | sed 's/:/./g')
echo "$day/$month/$year/$time"