#!/bin/bash

while true
do
    echo "=============================="
    echo "  FILE PERMISSION MANAGEMENT"
    echo "=============================="
    echo "1. Display file permissions"
    echo "2. Give read permission"
    echo "3. Give write permission"
    echo "4. Give execute permission"
    echo "5. Remove read permission"
    echo "6. Remove write permission"
    echo "7. Remove execute permission"
    echo "8. Give full permission"
    echo "9. Remove all permissions"
    echo "10. Change permission using numeric mode"
    echo "11. Exit"

    echo "Enter your choice:"
    read ch

    case $ch in

    1)
        read -p "Enter file name: " file
        ls -l "$file"
        ;;

    2)
        read -p "Enter file name: " file
        chmod u+r "$file"
        echo "Read permission granted."
        ;;

    3)
        read -p "Enter file name: " file
        chmod u+w "$file"
        echo "Write permission granted."
        ;;

    4)
        read -p "Enter file name: " file
        chmod u+x "$file"
        echo "Execute permission granted."
        ;;

    5)
        read -p "Enter file name: " file
        chmod u-r "$file"
        echo "Read permission removed."
        ;;

    6)
        read -p "Enter file name: " file
        chmod u-w "$file"
        echo "Write permission removed."
        ;;

    7)
        read -p "Enter file name: " file
        chmod u-x "$file"
        echo "Execute permission removed."
        ;;

    8)
        read -p "Enter file name: " file
        chmod 777 "$file"
        echo "Full permissions granted."
        ;;

    9)
        read -p "Enter file name: " file
        chmod 000 "$file"
        echo "All permissions removed."
        ;;

    10)
        read -p "Enter file name: " file
        read -p "Enter permission (e.g. 755): " perm
        chmod "$perm" "$file"
        echo "Permissions changed successfully."
        ;;

    11)
        echo "Exiting..."
        break
        ;;

    *)
        echo "Invalid choice! Please try again."
        ;;

    esac

    echo ""
done

: '
================================================================================
1. THEORY: File Permission Management in Linux (chmod)
================================================================================
- In Linux/Unix, every file and directory has 3 types of permissions for 3
  categories of users:
  * Categories:
    - u (User/Owner)
    - g (Group)
    - o (Others)
    - a (All = u + g + o)
  * Permissions:
    - r (Read)    = 4
    - w (Write)   = 2
    - x (Execute) = 1
- `chmod` (Change Mode) modifies file permissions using either:
  * Symbolic Mode: `chmod u+r file`, `chmod u-w file`, `chmod g+x file`
  * Numeric (Octal) Mode: `chmod 755 file` (7 = rwx, 5 = r-x, 5 = r-x)
- `ls -l file` displays the 10-character permission string (e.g., `-rwxr-xr--`).

================================================================================
2. PSEUDO-CODE
================================================================================
1. Start an infinite loop (`while true`).
2. Display the menu of 11 file permission options.
3. Read user choice `ch`.
4. Use `case $ch in`:
     1: Read filename -> run `ls -l "$file"`
     2-4: Read filename -> run `chmod u+r/u+w/u+x "$file"`
     5-7: Read filename -> run `chmod u-r/u-w/u-x "$file"`
     8: Read filename -> run `chmod 777 "$file"`
     9: Read filename -> run `chmod 000 "$file"`
     10: Read filename and octal code -> run `chmod "$perm" "$file"`
     11: Break loop and exit.
     *: Print "Invalid choice!".
5. Repeat until user chooses Exit (11).

================================================================================
3. POSSIBLE QUESTIONS (VIVA / EXAM)
================================================================================
Q1. What do the digits in `chmod 755` mean?
    -> 7 (4+2+1 = rwx) for Owner, 5 (4+0+1 = r-x) for Group, 5 (r-x) for Others.
Q2. What is the difference between `chmod u+x` and `chmod +x`?
    -> `u+x` adds execute permission only for the owner (user), whereas `+x`
       adds it for all (user, group, others) subject to umask.
Q3. What does `chmod 000` do?
    -> Removes all read, write, and execute permissions for owner, group, and
       others (though root can still access the file).
Q4. How do you check the current permissions of a file?
    -> Using `ls -l filename` or `stat filename`.
================================================================================
'
