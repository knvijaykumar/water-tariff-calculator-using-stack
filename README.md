# Water Tariff Calculator Using Stack

**CO2 | L3 | SDG 11 – Sustainable Cities and Communities**

## 1. Introduction

A municipality's billing system uses a postfix expression to calculate water charges and discounts for a household.

This project evaluates a given postfix expression using the **Stack Data Structure** in C.

## 2. Problem Statement

A municipality's billing system converts the tariff formula into the following postfix expression:

```text
40 5 * 12 3 / + 6 -
```

The program evaluates this expression using a stack and displays every push and pop operation.

## 3. Objectives

- Understand the working of a stack.
- Evaluate a postfix expression using stack operations.
- Display each push and pop operation.
- Handle malformed expressions and missing operands.
- Detect invalid inputs, division by zero, and arithmetic overflow.

## 4. Technologies Used

- **Programming Language:** C
- **Data Structure:** Stack
- **Compiler:** GCC
- **Standard:** C11

## 5. Postfix Expression Evaluation

**Given Expression:**

```text
40 5 * 12 3 / + 6 -
```

| Token | Operation | Stack |
|---|---|---|
| 40 | Push 40 | 40 |
| 5 | Push 5 | 40, 5 |
| * | 40 × 5 = 200 | 200 |
| 12 | Push 12 | 200, 12 |
| 3 | Push 3 | 200, 12, 3 |
| / | 12 ÷ 3 = 4 | 200, 4 |
| + | 200 + 4 = 204 | 204 |
| 6 | Push 6 | 204, 6 |
| - | 204 − 6 = 198 | 198 |

**Final Result: 198**

## 6. Stack Operations

The program uses the following stack operations:

- **Push:** Adds an element to the top of the stack.
- **Pop:** Removes the top element from the stack.
- **isEmpty:** Checks whether the stack is empty.
- **isFull:** Checks whether the stack is full.

## 7. Error Handling

The program handles the following errors:

- Missing operands (Stack Underflow).
- Extra operands in the expression.
- Invalid tokens.
- Empty expressions.
- Division by zero.
- Integer range errors.
- Arithmetic overflow.

If a malformed expression is entered, the program displays an appropriate error message instead of producing an incorrect result.

## 8. Time and Space Complexity

- **Time Complexity:** O(n), because each token is processed once.
- **Space Complexity:** O(n), because the stack may store up to n operands.

Here, n represents the number of tokens in the postfix expression.

## 9. How to Run the Project

Compile the program:

```bash
gcc -Wall -Wextra -std=c11 main.c -o main.exe
```

Run the program:

```bash
./main.exe
```

On Windows PowerShell:

```powershell
.\main.exe
```

## 10. Project Files

| File | Description |
|---|---|
| `main.c` | Main C source code |
| `sample_input.txt` | Sample expressions and test cases |
| `vijay.md` | Project explanation |
| `README.md` | Project documentation |

## 11. Expected Output

For the given postfix expression:

```text
40 5 * 12 3 / + 6 -
```

```text
Final Result: 198
```

## 12. Conclusion

This project demonstrates how a stack is used to evaluate postfix expressions in C. It also shows how to handle malformed expressions and arithmetic errors safely. The project helps understand the practical application of data structures in a municipal water billing calculation.

---

**SDG 11: Sustainable Cities and Communities**
