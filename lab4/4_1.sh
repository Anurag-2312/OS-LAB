file1=$1
file2=$2
result_file=$3

echo "OS lab3" > "$file1"
echo "OS lab4" > "$file2"

echo "Content of $file1:"
cat "$file1"

echo "Content of $file2:"
cat "$file2"

paste -d '\n' "$file1" "$file2" > "$result_file"

echo "Content of $result_file:"
cat "$result_file"

echo "Concatenated $file1 and $file2 line by line and stored in $result_file."
