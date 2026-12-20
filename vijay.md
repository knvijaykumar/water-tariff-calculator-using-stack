# Academic Documentation: Water Tariff Calculator Using Stack

## 1. Introduction
A **Stack** is a fundamental linear data structure that operates on the **LIFO (Last In, First Out)** principle. One of its classic applications in computer science is the evaluation of **postfix (Reverse Polish) expressions**, where operators follow their operands. This project applies stack-based postfix evaluation to a municipal water tariff billing formula.

## 2. Problem Definition
**Q3. Water Tariff Calculator (CO2 | L3 | SDG 11: Sustainable Cities and Communities)**

A municipality's billing system converts the tariff formula to postfix notation:
`40 5 * 12 3 / + 6 -`

The values represent litres-based charges and discounts for a household. The system must evaluate this expression using a stack, display every `push` and `pop` operation, and safely handle malformed expressions.

## 3. Objectives
- Implement an array-based stack in C with `push()`, `pop()`, `isEmpty()`, `isFull()`, and `displayStack()`.
- Implement `evaluatePostfix()` to parse and evaluate space-separated postfix expressions.
- Maintain correct operand order for non-commutative operators (`-` and `/`).
- Detect and report errors such as missing operands, extra operands, invalid tokens, division by zero, stack overflow/underflow, and empty or oversized inputs.

## 4. Algorithm
1. Initialize an empty stack.
2. Read the postfix expression and split it into tokens separated by whitespace.
3. If the expression has no tokens, report an **Empty Expression** error and stop.
4. For each token from left to right:
   - **If token is an integer operand:**
     - Check for stack overflow; if not full, `push(operand)` onto the stack.
   - **If token is an operator (`+`, `-`, `*`, `/`):**
     - Pop the top element as `rightOperand` (if empty, report **Missing Operand / Underflow**).
     - Pop the next element as `leftOperand` (if empty, report **Missing Operand / Underflow**).
     - If operator is `/` and `rightOperand == 0`, report **Division by Zero** and stop.
     - Compute `result = leftOperand <op> rightOperand`.
     - `push(result)` onto the stack.
   - **Otherwise:**
     - Report **Invalid Token** and stop.
5. After all tokens are processed:
   - If the stack has more than 1 element, report **Extra Operands Remaining** and stop.
   - Otherwise, `pop()` the single remaining element as the final result.

## 5. Pseudocode
```text
FUNCTION evaluatePostfix(expression):
    initStack(S)
    tokens = splitByWhitespace(expression)
    IF tokens is empty:
        PRINT "Error: Empty expression"
        RETURN failure

    FOR each token IN tokens:
        IF isInteger(token):
            IF isFull(S):
                PRINT "Error: Stack Overflow"
                RETURN failure
            push(S, toInt(token))
        ELSE IF isOperator(token):
            IF isEmpty(S): RETURN underflowError
            right = pop(S)
            IF isEmpty(S): RETURN underflowError
            left = pop(S)
            IF token == '/' AND right == 0:
                PRINT "Error: Division by zero"
                RETURN failure
            result = applyOperator(left, right, token)
            push(S, result)
        ELSE:
            PRINT "Error: Invalid token"
            RETURN failure

    IF size(S) > 1:
        PRINT "Error: Extra operands remaining"
        RETURN failure

    RETURN pop(S)
END FUNCTION
```

## 6. Stack Implementation
The stack is implemented using a fixed-size integer array `items[MAX_STACK_SIZE]` (`MAX_STACK_SIZE = 100`) and an integer `top` initialized to `-1`:
- `isEmpty()`: returns `top == -1`.
- `isFull()`: returns `top == MAX_STACK_SIZE - 1`.
- `push(value)`: increments `top` and stores `value` at `items[top]`.
- `pop()`: returns `items[top]` and decrements `top`.
- `displayStack()`: prints elements from index `0` to `top`.

## 7. Step-by-Step Evaluation Table
Expression: `40 5 * 12 3 / + 6 -`

| Step | Token | Action | Operation | Stack (Bottom -> Top) |
|------|-------|--------|-----------|-----------------------|
| 1 | `40` | `PUSH 40` | - | `[40]` |
| 2 | `5` | `PUSH 5` | - | `[40, 5]` |
| 3 | `*` | `POP 5`, `POP 40`, `PUSH 200` | `40 * 5 = 200` | `[200]` |
| 4 | `12` | `PUSH 12` | - | `[200, 12]` |
| 5 | `3` | `PUSH 3` | - | `[200, 12, 3]` |
| 6 | `/` | `POP 3`, `POP 12`, `PUSH 4` | `12 / 3 = 4` | `[200, 4]` |
| 7 | `+` | `POP 4`, `POP 200`, `PUSH 204` | `200 + 4 = 204` | `[204]` |
| 8 | `6` | `PUSH 6` | - | `[204, 6]` |
| 9 | `-` | `POP 6`, `POP 204`, `PUSH 198` | `204 - 6 = 198` | `[198]` |

Final Pop: `198`.

## 8. Sample Input and Output
- **Input:** `40 5 * 12 3 / + 6 -` -> **Output:** `198`
- **Input:** `10 20 +` -> **Output:** `30`
- **Input:** `50 10 -` -> **Output:** `40`
- **Input:** `8 4 /` -> **Output:** `2`
- **Input:** `5 3 * 2 +` -> **Output:** `17`

## 9. Malformed Expression Handling
- **Missing operands (`10 +`):** Detected when popping for an operator finds an empty stack; reports stack underflow and halts.
- **Extra operands (`10 20`):** Detected at the end when `stack.top > 0`; reports remaining operands and halts.
- **Invalid tokens (`10 abc +`):** Detected when a token is neither a valid integer (validated via `strtol()`) nor `+`, `-`, `*`, `/`.
- **Integer range & arithmetic overflow (`2147483647 1 +`, `-2147483648 -1 /`):** Checked using `strtol()` bounds and pre-operation overflow guards for `+`, `-`, `*`, and `INT_MIN / -1`.
- **Division by zero (`10 0 /`):** Checked before executing `/` when `rightOperand == 0`.
- **Empty expression:** Detected when `strtok` returns `NULL` on the first call.
- **Oversized expression:** Checked against `MAX_EXPR_LEN` (255 characters).

## 10. Time Complexity Analysis
Let $n$ be the number of tokens in the postfix expression:
- **Push:** $O(1)$ (direct array index increment).
- **Pop:** $O(1)$ (direct array index decrement).
- **Complete Postfix Evaluation:** $O(n)$.

**Why:** Each token in the expression is scanned and processed **only once** from left to right, and each token triggers at most a constant number of $O(1)$ stack and arithmetic operations.

## 11. Space Complexity Analysis
- **Stack:** $O(n)$ in the worst case (e.g., if all operands are pushed before operators appear, bounded by `MAX_STACK_SIZE`).
- **Overall Auxiliary Space:** $O(n)$ for storing the expression copy and the stack.

## 12. Conclusion
The Water Tariff Calculator demonstrates how an array-based stack efficiently evaluates postfix expressions in $O(n)$ time. By tracing every push and pop and validating all edge cases, the program provides a reliable, beginner-friendly, and examination-ready implementation aligned with SDG 11.

