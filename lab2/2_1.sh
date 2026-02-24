echo "Enter an integer: "
read num

sign=""
if [ $num -lt 0 ]; then
  sign="-"
  num=$(( -num ))
fi

reversed=0
while [ $num -ne 0 ]; do
  digit=$((num % 10))          
  reversed=$((reversed * 10 + digit))  
  num=$((num / 10))            
done

echo "Reversed integer: ${sign}${reversed}"
