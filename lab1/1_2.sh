if [ $# -ne 1 ]; then
  echo "Usage: $0 <distance_in_meters>"
  exit 1
fi
distance_m=$1
distance_km=$(echo "scale=3; $distance_m / 1000" | bc)
distance_cm=$(echo "$distance_m * 100" | bc)
echo "Distance in meters: $distance_m m"
echo "Distance in kilometers: $distance_km km"
echo "Distance in centimeters: $distance_cm cm"
