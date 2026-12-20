#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>

#define MAX_STACK_SIZE 100
#define MAX_EXPR_LEN 256

/* Array-based Stack structure */
typedef struct {
    int items[MAX_STACK_SIZE];
    int top;
} Stack;

/* Function prototypes */
void initStack(Stack *s);
int isEmpty(const Stack *s);
int isFull(const Stack *s);
int push(Stack *s, int value);
int pop(Stack *s, int *success);
void displayStack(const Stack *s);
int isValidInteger(const char *token, int *value);
int isOperator(const char *token);
int evaluatePostfix(const char *expression, int *finalResult);
void showStackExplanation(void);
void clearInputBuffer(void);

int main(void) {
    int choice;
    char expression[MAX_EXPR_LEN];
    const char *defaultTariffExpr = "40 5 * 12 3 / + 6 -";
    int result = 0;

    printf("============================================================\n");
    printf("   MUNICIPAL WATER TARIFF CALCULATOR (STACK & POSTFIX)\n");
    printf("   SDG 11: Sustainable Cities and Communities\n");
    printf("============================================================\n");

    while (1) {
        printf("\n--- MAIN MENU ---\n");
        printf("1. Evaluate the given water tariff expression\n");
        printf("2. Enter a custom postfix expression\n");
        printf("3. View stack operation explanation\n");
        printf("4. Exit\n");
        printf("Enter your choice (1-4): ");

        if (scanf("%d", &choice) != 1) {
            printf("\n[Error] Invalid menu input. Please enter a number between 1 and 4.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer(); /* Consume trailing newline */

        switch (choice) {
            case 1:
                printf("\nEvaluating Water Tariff Expression: \"%s\"\n", defaultTariffExpr);
                if (evaluatePostfix(defaultTariffExpr, &result)) {
                    printf("\n------------------------------------------------------------\n");
                    printf("Final Water Tariff Amount: %d\n", result);
                    printf("------------------------------------------------------------\n");
                }
                break;

            case 2:
                printf("\nEnter a space-separated postfix expression (max %d chars):\n> ", MAX_EXPR_LEN - 1);
                if (fgets(expression, sizeof(expression), stdin) == NULL) {
                    printf("\n[Error] Failed to read input.\n");
                    break;
                }

                /* Check if input exceeded MAX_EXPR_LEN - 1 */
                size_t len = strlen(expression);
                if (len > 0 && expression[len - 1] != '\n') {
                    int extra = getchar();
                    if (extra != '\n' && extra != EOF) {
                        clearInputBuffer();
                        printf("\n[Error] Expression exceeds maximum supported length of %d characters.\n", MAX_EXPR_LEN - 1);
                        break;
                    }
                } else if (len > 0 && expression[len - 1] == '\n') {
                    expression[len - 1] = '\0'; /* Remove trailing newline */
                }

                printf("\nEvaluating Custom Expression: \"%s\"\n", expression);
                if (evaluatePostfix(expression, &result)) {
                    printf("\n------------------------------------------------------------\n");
                    printf("Final Result: %d\n", result);
                    printf("------------------------------------------------------------\n");
                }
                break;

            case 3:
                showStackExplanation();
                break;

            case 4:
                printf("\nExiting Water Tariff Calculator. Goodbye!\n");
                return 0;

            default:
                printf("\n[Error] Invalid choice. Please select 1, 2, 3, or 4.\n");
        }
    }

    return 0;
}

/* Initialize stack to empty state */
void initStack(Stack *s) {
    s->top = -1;
}

/* Check if stack is empty */
int isEmpty(const Stack *s) {
    return s->top == -1;
}

/* Check if stack is full */
int isFull(const Stack *s) {
    return s->top == MAX_STACK_SIZE - 1;
}

/* Push an element onto the stack; returns 1 on success, 0 on overflow */
int push(Stack *s, int value) {
    if (isFull(s)) {
        printf("[Error] Stack Overflow! Cannot push %d (stack capacity %d reached).\n", value, MAX_STACK_SIZE);
        return 0;
    }
    s->top++;
    s->items[s->top] = value;
    printf("  -> PUSH %d\n", value);
    return 1;
}

/* Pop an element from the stack; sets *success to 1 on success, 0 on underflow */
int pop(Stack *s, int *success) {
    if (isEmpty(s)) {
        printf("[Error] Stack Underflow! Cannot pop from an empty stack.\n");
        *success = 0;
        return 0;
    }
    int value = s->items[s->top];
    s->top--;
    printf("  <- POP  %d\n", value);
    *success = 1;
    return value;
}

/* Display all elements currently in the stack from bottom to top */
void displayStack(const Stack *s) {
    printf("  Stack [bottom -> top]: ");
    if (isEmpty(s)) {
        printf("(empty)\n");
        return;
    }
    printf("[ ");
    for (int i = 0; i <= s->top; i++) {
        printf("%d", s->items[i]);
        if (i < s->top) {
            printf(", ");
        }
    }
    printf(" ]\n");
}

/* Check if token is a valid integer within int range using strtol */
int isValidInteger(const char *token, int *value) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }

    int i = 0;
    if (token[0] == '-' || token[0] == '+') {
        if (token[1] == '\0') {
            return 0; /* Just '+' or '-' is an operator, not an integer */
        }
        i = 1;
    }

    for (; token[i] != '\0'; i++) {
        if (!isdigit((unsigned char)token[i])) {
            return 0;
        }
    }

    errno = 0;
    char *endptr = NULL;
    long parsed = strtol(token, &endptr, 10);

    if (errno == ERANGE || parsed < INT_MIN || parsed > INT_MAX) {
        printf("[Error] Integer '%s' is out of supported int range (%d to %d).\n", token, INT_MIN, INT_MAX);
        return -1; /* Distinct from 0 so caller knows it was an out-of-range number */
    }

    if (endptr == token || *endptr != '\0') {
        return 0;
    }

    *value = (int)parsed;
    return 1;
}

/* Check if token is one of the supported binary operators */
int isOperator(const char *token) {
    return (strlen(token) == 1 &&
            (token[0] == '+' || token[0] == '-' || token[0] == '*' || token[0] == '/'));
}

/* Evaluate a space-separated postfix expression using a stack */
int evaluatePostfix(const char *expression, int *finalResult) {
    Stack stack;
    initStack(&stack);

    /* Copy expression because strtok modifies the string */
    char exprCopy[MAX_EXPR_LEN];
    if (strlen(expression) >= MAX_EXPR_LEN) {
        printf("[Error] Expression exceeds maximum supported length of %d characters.\n", MAX_EXPR_LEN - 1);
        return 0;
    }
    strcpy(exprCopy, expression);

    char *token = strtok(exprCopy, " \t\r\n");
    if (token == NULL) {
        printf("[Error] Empty expression! Please provide a valid postfix expression.\n");
        return 0;
    }

    int step = 1;
    while (token != NULL) {
        int operandValue = 0;

        printf("\nStep %d: Token = '%s'\n", step++, token);

        int intStatus = isValidInteger(token, &operandValue);
        if (intStatus == -1) {
            return 0; /* Out of int range error already printed */
        } else if (intStatus == 1) {
            if (!push(&stack, operandValue)) {
                return 0; /* Stack overflow */
            }
            displayStack(&stack);
        } else if (isOperator(token)) {
            int popOk = 0;

            /* Pop right operand first, then left operand */
            if (isEmpty(&stack)) {
                printf("[Error] Missing operands for operator '%s' (stack underflow).\n", token);
                return 0;
            }
            int rightOperand = pop(&stack, &popOk);
            if (!popOk) return 0;

            if (isEmpty(&stack)) {
                printf("[Error] Missing second operand for operator '%s' (stack underflow).\n", token);
                return 0;
            }
            int leftOperand = pop(&stack, &popOk);
            if (!popOk) return 0;

            int opResult = 0;
            switch (token[0]) {
                case '+':
                    if ((rightOperand > 0 && leftOperand > INT_MAX - rightOperand) ||
                        (rightOperand < 0 && leftOperand < INT_MIN - rightOperand)) {
                        printf("[Error] Addition overflow (%d + %d).\n", leftOperand, rightOperand);
                        return 0;
                    }
                    opResult = leftOperand + rightOperand;
                    break;
                case '-':
                    if ((rightOperand < 0 && leftOperand > INT_MAX + rightOperand) ||
                        (rightOperand > 0 && leftOperand < INT_MIN + rightOperand)) {
                        printf("[Error] Subtraction overflow (%d - %d).\n", leftOperand, rightOperand);
                        return 0;
                    }
                    opResult = leftOperand - rightOperand;
                    break;
                case '*':
                    if (leftOperand > 0) {
                        if (rightOperand > 0 && leftOperand > INT_MAX / rightOperand) {
                            printf("[Error] Multiplication overflow (%d * %d).\n", leftOperand, rightOperand);
                            return 0;
                        }
                        if (rightOperand < 0 && rightOperand < INT_MIN / leftOperand) {
                            printf("[Error] Multiplication overflow (%d * %d).\n", leftOperand, rightOperand);
                            return 0;
                        }
                    } else if (leftOperand < 0) {
                        if (rightOperand > 0 && leftOperand < INT_MIN / rightOperand) {
                            printf("[Error] Multiplication overflow (%d * %d).\n", leftOperand, rightOperand);
                            return 0;
                        }
                        if (rightOperand < 0 && leftOperand < INT_MAX / rightOperand) {
                            printf("[Error] Multiplication overflow (%d * %d).\n", leftOperand, rightOperand);
                            return 0;
                        }
                    }
                    opResult = leftOperand * rightOperand;
                    break;
                case '/':
                    if (rightOperand == 0) {
                        printf("[Error] Division by zero is not allowed (%d / 0).\n", leftOperand);
                        return 0;
                    }
                    if (leftOperand == INT_MIN && rightOperand == -1) {
                        printf("[Error] Division overflow (%d / -1 exceeds INT_MAX).\n", INT_MIN);
                        return 0;
                    }
                    opResult = leftOperand / rightOperand;
                    break;
            }

            printf("  Operation: %d %c %d = %d\n", leftOperand, token[0], rightOperand, opResult);

            if (!push(&stack, opResult)) {
                return 0; /* Stack overflow */
            }
            displayStack(&stack);
        } else {
            printf("[Error] Invalid token '%s'. Only integers and operators (+, -, *, /) are allowed.\n", token);
            return 0;
        }

        token = strtok(NULL, " \t\r\n");
    }

    /* After processing all tokens, exactly one result must remain on the stack */
    if (stack.top > 0) {
        printf("\n[Error] Malformed expression: %d extra operand(s) remaining on the stack.\n", stack.top + 1);
        displayStack(&stack);
        return 0;
    }

    int popOk = 0;
    *finalResult = pop(&stack, &popOk);
    if (!popOk) {
        return 0;
    }

    return 1;
}

/* Display educational explanation of stack operations in postfix evaluation */
void showStackExplanation(void) {
    printf("\n============================================================\n");
    printf("   STACK OPERATION EXPLANATION (POSTFIX EVALUATION)\n");
    printf("============================================================\n");
    printf("1. A Stack follows LIFO (Last In, First Out) order.\n");
    printf("2. In Postfix (Reverse Polish) notation, operators follow\n");
    printf("   their operands, eliminating the need for parentheses.\n");
    printf("3. Evaluation Rules:\n");
    printf("   - Read the expression token by token from left to right.\n");
    printf("   - If the token is an operand (number), PUSH it onto the stack.\n");
    printf("   - If the token is an operator (+, -, *, /):\n");
    printf("     a) POP the top value as the RIGHT operand.\n");
    printf("     b) POP the next value as the LEFT operand.\n");
    printf("     c) Compute: LEFT <operator> RIGHT.\n");
    printf("     d) PUSH the result back onto the stack.\n");
    printf("4. At the end, the stack must contain exactly ONE value:\n");
    printf("   the final evaluated result.\n");
    printf("============================================================\n");
}

/* Clear remaining characters from standard input */
void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard */
    }
}

