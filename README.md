# Water Tariff Calculator Using Stack

A C console application that evaluates municipal water tariff formulas expressed in **postfix (Reverse Polish) notation** using an **array-based stack**.

---

## Problem Statement

**Q3. Water Tariff Calculator (CO2 | L3 | SDG 11: Sustainable Cities and Communities)**

A municipality's billing system converts the tariff formula to postfix notation:

```
40 5 * 12 3 / + 6 -
```

The values represent litres-based charges and discounts for a household.

### Main Tasks
1. Evaluate the postfix expression using a stack, showing every push and pop.
2. Write a C function for postfix evaluation.
3. Identify what happens if the expression is malformed (for example, missing operand) and how the code should respond.

---

## SDG 11 Connection

**SDG 11: Sustainable Cities and Communities** emphasizes resilient, transparent, and resource-efficient urban infrastructure. Accurate, automated, and auditable water tariff calculation helps municipalities manage water resources fairly, encourage conservation through tiered charges and discounts, and reduce billing errors.

---

## Project Objectives

- Implement an array-based **Stack** data structure in C (`push`, `pop`, `isEmpty`, `isFull`, `displayStack`).
- Evaluate space-separated postfix expressions token by token.
- Display a step-by-step trace of every `PUSH`, `POP`, arithmetic operation, and stack state.
- Detect and gracefully handle malformed expressions and runtime errors.

---

## Features

- **Menu-driven console interface**:
  1. Evaluate the given water tariff expression (`40 5 * 12 3 / + 6 -`)
  2. Enter a custom postfix expression
  3. View stack operation explanation
  4. Exit
- **Step-by-step stack trace** after every token.
- **Comprehensive error handling**:
  - Missing operands / stack underflow
  - Extra operands remaining after evaluation
  - Invalid tokens
  - Division by zero
  - Stack overflow
  - Empty expressions
  - Expressions exceeding maximum supported length

---

## Technologies Used

- **Language:** C
- **Compiler:** GCC / MinGW
- **Editor:** Visual Studio Code
- **Data Structure:** Array-based Stack (no external libraries, no database)

---

## Postfix Notation & Stack Data Structure

### Postfix Notation
In **postfix notation** (Reverse Polish Notation), operators are placed *after* their operands (e.g., `40 5 *` instead of `40 * 5`). This removes the need for parentheses and operator precedence rules during evaluation, making it ideal for stack-based calculators.

### Stack Data Structure
A **Stack** is a linear data structure following **LIFO (Last In, First Out)**.
- **Operands** are pushed onto the stack.
- When an **operator** is encountered, the top two operands are popped (first pop = right operand, second pop = left operand), the operation is performed, and the result is pushed back onto the stack.

---

## Compilation and Execution

### Using GCC / MinGW (Terminal)
```bash
gcc -Wall -Wextra main.c -o main
./main        # On Linux/macOS
main.exe      # On Windows
```

### Using Visual Studio Code
1. Open the `water-tariff-calculator` folder in VS Code.
2. Open `main.c`.
3. Press `Ctrl + Shift + B` to build using `.vscode/tasks.json`.
4. Press `F5` to run/debug using `.vscode/launch.json`.

---

## Sample Output

```text
Evaluating Water Tariff Expression: "40 5 * 12 3 / + 6 -"

Step 1: Token = '40'
  -> PUSH 40
  Stack [bottom -> top]: [ 40 ]

Step 2: Token = '5'
  -> PUSH 5
  Stack [bottom -> top]: [ 40, 5 ]

Step 3: Token = '*'
  <- POP  5
  <- POP  40
  Operation: 40 * 5 = 200
  -> PUSH 200
  Stack [bottom -> top]: [ 200 ]

...

Step 9: Token = '-'
  <- POP  6
  <- POP  204
  Operation: 204 - 6 = 198
  -> PUSH 198
  Stack [bottom -> top]: [ 198 ]
  <- POP  198

------------------------------------------------------------
Final Water Tariff Amount: 198
------------------------------------------------------------
```

