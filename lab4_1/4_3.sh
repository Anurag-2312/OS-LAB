echo "Calculator"
echo "1. Add"
echo "2. Subtract"
echo "3. Multiply"
echo "4. Divide"
read -p "Enter your choice (1-4): " choice
read -p "Enter first number: " num1
read -p "Enter second number: " num2
case $choice in
    1)
        echo "Result: $((num1 + num2))"
        ;;
    2)
        echo "Result: $((num1 - num2))"
        ;;
    3)
        echo "Result: $((num1 * num2))"
        ;;
    4)
        if [[ $num2 -eq 0 ]]; then
            echo "Error: Division by zero is not allowed."
        else
            echo "Result: $(echo "scale=2; $num1 / $num2" | bc)"
        fi
        ;;
    *)
        echo "Invalid choice."
        ;;
esac

