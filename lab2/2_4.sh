ps_ef_output=$(ps -ef)
ps_ux_output=$(ps -ux)
echo "running..."

# Find processes with parent ID 2 in ps -ef output
while IFS= read -r line; do
  parent_id=$(echo "$line" | awk '{print $3}')
  if [[ $parent_id -eq 2 ]]; then
    # Extract process ID from ps -ef output
    process_id=$(echo "$line" | awk '{print $2}')

    # Find process details in ps -ux output
    while IFS= read -r line; do
      current_process_id=$(echo "$line" | awk '{print $2}')
      if [[ $current_process_id -eq $process_id ]]; then
        echo "$line"
        break
      fi
    done <<< "$ps_ux_output"  # Fix: use proper heredoc syntax
  fi
done <<< "$ps_ef_output"  # Fix: use proper heredoc syntax