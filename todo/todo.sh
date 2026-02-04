#!/bin/bash

# Persistence file
TODO_FILE="$HOME/.todo_list.txt"

# Create file if it doesn't exist
touch "$TODO_FILE"

while true; do
    clear
    echo "=== MY TODO LIST ==="
    echo "--------------------"

    # Display list with line numbers
    if [ ! -s "$TODO_FILE" ]; then
        echo "(List is empty)"
    else
        nl -w2 -s'. ' "$TODO_FILE"
    fi

    echo "--------------------"
    echo "[a] Add  [d] Delete/Done  [q] Quit"
    read -p "Selection: " choice

    case $choice in
        a)
            read -p "Enter new task: " task
            if [ -n "$task" ]; then
                echo "[ ] $task" >> "$TODO_FILE"
            fi
            ;;
        d)
            read -p "Enter task number to mark done/delete: " num
            # Use sed to remove the line by number
            sed -i "${num}d" "$TODO_FILE"
            ;;
        q)
            echo "Goodbye!"
            exit 0
            ;;
        *)
            echo "Invalid option."
            sleep 1
            ;;
    esac
done
