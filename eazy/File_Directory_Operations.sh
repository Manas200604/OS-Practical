#!/bin/bash

while true
do
    echo " "
    echo "===== FILE AND DIRECTORY OPERATIONS ====="
    echo "1. Create a file"
    echo "2. Display file contents"
    echo "3. Copy a file"
    echo "4. Move a file"
    echo "5. Rename a file"
    echo "6. Delete a file"
    echo "7. Create a directory"
    echo "8. Remove a directory"
    echo "9. List files and directories"
    echo "10. Display current directory"
    echo "11. Change directory"
    echo "12. Search for a file"
    echo "13. Count lines in a file"
    echo "14. Display file permissions"
    echo "15. Display file details"
    echo "16. Exit"

    echo " "
    read -p "Enter your choice: " ch

    case $ch in

    1)
        read -p "Enter file name: " file
        touch "$file"
        echo "File created successfully"
        ;;

    2)
        read -p "Enter file name: " file
        cat "$file"
        ;;

    3)
        read -p "Enter source file: " src
        read -p "Enter destination: " dest
        cp "$src" "$dest"
        echo "File copied successfully"
        ;;

    4)
        read -p "Enter file name: " src
        read -p "Enter destination: " dest
        mv "$src" "$dest"
        echo "File moved successfully"
        ;;

    5)
        read -p "Enter old file name: " old
        read -p "Enter new file name: " new
        mv "$old" "$new"
        echo "File renamed successfully"
        ;;

    6)
        read -p "Enter file name: " file
        rm -i "$file"
        ;;

    7)
        read -p "Enter directory name: " dir
        mkdir "$dir"
        echo "Directory created successfully"
        ;;

    8)
        read -p "Enter directory name: " dir
        rmdir "$dir"
        echo "Directory removed successfully (if empty)"
        ;;

    9)
        ls -l
        ;;

    10)
        pwd
        ;;

    11)
        read -p "Enter directory path: " dir
        cd "$dir" || echo "Directory not found"
        ;;

    12)
        read -p "Enter file name to search: " file
        find . -name "$file"
        ;;

    13)
        read -p "Enter file name: " file
        wc -l "$file"
        ;;

    14)
        read -p "Enter file name: " file
        ls -l "$file"
        ;;

    15)
        read -p "Enter file name: " file
        stat "$file"
        ;;

    16)
        echo "Exiting..."
        exit
        ;;

    *)
        echo "Invalid choice! Please try again."
        ;;

    esac
done

: '
================================================================================
1. THEORY: File and Directory Operations in Linux Shell
================================================================================
- This menu-driven Bash script demonstrates essential Linux filesystem
  commands for managing files and directories:
  * `touch`: Creates an empty file (or updates its timestamp).
  * `cat`: Displays the contents of a file.
  * `cp`: Copies a file from source to destination.
  * `mv`: Moves or renames a file/directory.
  * `rm -i`: Deletes a file interactively (asks for confirmation).
  * `mkdir` / `rmdir`: Creates / removes an empty directory.
  * `ls -l`: Lists files and directories in long format.
  * `pwd` / `cd`: Prints current working directory / changes directory.
  * `find . -name`: Searches for a file in the current directory tree.
  * `wc -l`: Counts the number of lines in a file.
  * `stat`: Displays detailed metadata (size, inode, permissions, timestamps).

================================================================================
2. PSEUDO-CODE
================================================================================
1. Start an infinite loop (`while true`).
2. Display the menu of 16 file/directory operations.
3. Read user choice `ch`.
4. Use `case $ch in`:
     Execute the corresponding Linux command (`touch`, `cat`, `cp`, `mv`,
     `rm -i`, `mkdir`, `rmdir`, `ls -l`, `pwd`, `cd`, `find`, `wc -l`, `stat`)
     using the user-provided file or directory names.
     16: Exit the script.
     *: Print "Invalid choice!".
5. Repeat until user chooses Exit (16).

================================================================================
3. POSSIBLE QUESTIONS (VIVA / EXAM)
================================================================================
Q1. What is the difference between `rmdir` and `rm -r`?
    -> `rmdir` only removes empty directories, whereas `rm -r` recursively
       deletes a directory along with all its contents.
Q2. Why is `mv` used for both moving and renaming a file?
    -> In Unix/Linux, renaming a file is just moving it to a new name in the
       same directory.
Q3. What does `rm -i` do?
    -> The `-i` flag prompts the user for confirmation before deleting each file.
Q4. What information does `stat` show that `ls -l` does not?
    -> `stat` shows inode number, block size, exact access/modify/change
       timestamps, and device ID.
================================================================================
'
