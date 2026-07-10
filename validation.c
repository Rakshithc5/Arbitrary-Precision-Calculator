/*====================================================================
    FILE        : validation.c
    PROJECT     : Arbitrary Precision Calculator
    DESCRIPTION : Input Validation Functions
====================================================================*/

#include "apc.h"    // Header file containing declarations

/*--------------------------------------------------------------------
    VALIDATE COMPLETE COMMAND LINE ARGUMENTS
--------------------------------------------------------------------*/
Status validate_arguments(int argc, char *argv[])
{
    if (argc != 4)
    {
        printf("\nERROR: Invalid number of arguments\n"); // Invalid argument count
        printf("Usage : ./apc <operand1> <operator> <operand2>\n"); // Correct usage format
        printf("Example:\n");
        printf("./apc 123 + 456\n"); // Addition example
        printf("./apc 100 - 50\n");  // Subtraction example
        printf("./apc 12 x 12\n");   // Multiplication example
        printf("./apc 100 / 10\n");  // Division example
        return FAILURE;              // Validation failed
    }

    if (validate_operand(argv[1]) == FAILURE)
    {
        printf("\nERROR: Invalid Operand1\n"); // First operand invalid
        printf("Operand should contain only digits or a leading '-'\n");
        printf("Examples: 123, -456\n");
        return FAILURE;
    }

    if (validate_operator(argv[2]) == FAILURE)
    {
        printf("\nERROR: Invalid Operator '%s'\n", argv[2]); // Invalid operator
        printf("Allowed operators are:\n");
        printf("+  Addition\n");
        printf("-  Subtraction\n");
        printf("x  Multiplication\n");
        printf("/  Division\n");
        printf("\nExample:\n");
        printf("./apc 100 + 200\n");
        return FAILURE;
    }

    if (validate_operand(argv[3]) == FAILURE)
    {
        printf("\nERROR: Invalid Operand2\n"); // Second operand invalid
        printf("Operand should contain only digits or a leading '-'\n");
        printf("Examples: 123, -456\n");
        return FAILURE;
    }

    return SUCCESS; // All validations passed
}

/*--------------------------------------------------------------------
    VALIDATE OPERAND
    Example:
        12345  -> Valid
        12a45  -> Invalid
--------------------------------------------------------------------*/
Status validate_operand(char *str)
{
    int i = 0; // Index variable

    if (str == NULL || *str == '\0')
        return FAILURE; // Empty string is invalid

    if (str[0] == '-')
    {
        if (str[1] == '\0')
            return FAILURE; // Only '-' is invalid

        i = 1; // Skip negative sign
    }

    for (; str[i] != '\0'; i++)
    {
        if (!isdigit(str[i]))
            return FAILURE; // Non-digit character found
    }

    return SUCCESS; // Operand is valid
}

/*--------------------------------------------------------------------
    VALIDATE OPERATOR
    Supported:
        +
        -
        *
        x
        /
--------------------------------------------------------------------*/
Status validate_operator(char *op)
{
    if (op == NULL)
        return FAILURE; // Null operator

    if (strlen(op) != 1)
        return FAILURE; // Operator must be one character

    switch (op[0])
    {
        case '+':
        case '-':
        case '*':
        case 'x':
        case '/':
            return SUCCESS; // Valid operator

        default:
            return FAILURE; // Invalid operator
    }
}

/*--------------------------------------------------------------------
    VALIDATE DIVISION BY ZERO
--------------------------------------------------------------------*/
Status validate_divisor(BigInt *num)
{
    Node *temp; // Traversal pointer

    if (num == NULL || num->head == NULL)
        return FAILURE; // Invalid number

    temp = num->head; // Start from first digit

    while (temp)
    {
        if (temp->data != 0)
            return SUCCESS; // Non-zero digit found

        temp = temp->next; // Move to next digit
    }

    return FAILURE; // Number is zero
}
