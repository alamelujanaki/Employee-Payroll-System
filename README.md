# Payroll Management System

## Overview

The Payroll Management System is a simple application developed using the C programming language to manage employee information and calculate salaries.

It allows users to add, update, and search employee records, generate salary slips, and view payroll information. Employee records are stored in a CSV file using file handling.

## Features

- Add new employee details.
- Update existing employee information.
- Search employees using Employee ID.
- Automatically calculate employee salaries.
- Generate detailed salary slips.
- View all employee payroll records.
- Calculate the total company payroll.
- Store and retrieve employee data using CSV file handling.

## Technologies Used

- C Programming Language
- Structures
- Arrays and Functions
- File Handling
- CSV File Storage

## Salary Calculation

The system uses the following salary calculation rules:

| Component | Calculation |
|---|---|
| HRA | 20% of Basic Salary |
| DA | 10% of Basic Salary |
| Gross Salary | Basic + HRA + DA |
| Deductions | 17% of Gross Salary |
| Net Salary | Gross Salary - Deductions |

## How to Run

### 1. Compile the Program

```bash
gcc payroll_system.c -o payroll
```

### 2. Run the Program

**Windows:**
```bash
payroll.exe
```

**Linux / macOS:**
```bash
./payroll
```

## Application Menu

```text
1 Add employee
2 Update employee
3 Search employee
4 Generate salary slip
5 List payroll records
6 Exit
```

## Limitations

- Supports a maximum of 100 employees.
- Employee IDs must be unique.
- Basic salary cannot be negative.
- Uses a command-line interface.
- Stores data locally in a CSV file.

## Concepts Implemented

- Structures and arrays
- Functions and modular programming
- Conditional statements and loops
- File handling in C
- CSV file operations
- Basic salary calculations

## Conclusion

The Payroll Management System provides a simple way to manage employee records and automate basic salary calculations using C programming concepts.
