echo "Enter your user ID:"
read user_id
if [ "$user_id" == "Anurag" ]; then
    correct_password="pass123"
elif [ "$user_id" == "shivam" ]; then
    correct_password="pass234"
else
    echo "Incorrect ID"
    exit 1
fi
echo "Enter password:"
read password
if [ "$password" == "$correct_password" ]; then
    echo "Welcome, $user_id!"
else
    echo "Incorrect Password"
fi

