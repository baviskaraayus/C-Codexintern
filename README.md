# CODEXINTERN C Internship Tasks

This repository contains solutions for the 4 internship tasks.

## Tasks Implemented
1. **Calculator in C** (`task1_calculator.c`)  
   - Performs +, -, *, /, % with error handling.

2. **Student Management System** (`task2_students.c`)  
   - Add, display, search student records.  
   - Data saved in `students.dat` file.

3. **Bank Management System** (`task3_bank.c`)  
   - Create account, deposit, withdraw, check balance, list accounts.  
   - Data saved in `accounts.dat` file.

4. **Stack Implementation** (`task4_stack.c`)  
   - Stack using Array and Linked List.  
   - Supports push, pop, peek, display.

## Compilation & Run Instructions

### Compile
```bash
gcc task1_calculator.c -o calculator
gcc task2_students.c -o students
gcc task3_bank.c -o bank
gcc task4_stack.c -o stack
```

### Run
```bash
./calculator
./students
./bank
./stack
```

## Notes
- Ensure you have GCC installed.
- The `.dat` files will be created automatically for Student and Bank systems.
- Sample I/O is shown during runtime menus.
