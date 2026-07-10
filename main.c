/*====================================================================

```
            ARBITRARY PRECISION CALCULATOR
```

======================================================================

Name        : Rakshith C
Batch No    : 26001B
Date        : 18/06/2026

## Description :

The Arbitrary Precision Calculator (APC) is implemented using a
Doubly Linked List (DLL) to perform arithmetic operations on
integers of unlimited size. Since each digit is stored in a
separate node, the calculator can handle numbers that exceed the
range of built-in C data types.

## Features :

1. Addition of large integers
2. Subtraction of large integers
3. Multiplication of large integers
4. Division of large integers
5. Support for positive and negative numbers
6. Dynamic memory allocation using DLL
7. Command-line based execution
8. Input validation and error handling

## Supported Operations :

Addition
Subtraction
x   Multiplication
/   Division

## Example Executions :

./apc 123 + 456
./apc 1000 - 1
./apc -5 + 10
./apc -5 x -10
./apc 20 / 5

## Data Structure Used :

Doubly Linked List (DLL)

====================================================================*/

#include "apc.h"    // Header file containing declarations

int main(int argc, char *argv[])
{
    BigInt num1 = {NULL, NULL};      // First operand
    BigInt num2 = {NULL, NULL};      // Second operand
    BigInt result = {NULL, NULL};    // Stores final result

    char operator;                   // Arithmetic operator

    display_banner();                // Display project banner

    /* Validate CLA */
    if (validate_arguments(argc, argv) == FAILURE)
    {
       display_error("Usage: ./apc <operand1> <operator> <operand2>"); // Invalid arguments
        return FAILURE;
    }

    operator = argv[2][0];           // Extract operator

    /* Convert strings to BigInt */
    if (create_bigint(&num1, argv[1]) == FAILURE)
    {
        display_error("Failed to create Operand1"); // Operand1 conversion failed
        return FAILURE;
    }

    if (create_bigint(&num2, argv[3]) == FAILURE)
    {
        display_error("Failed to create Operand2"); // Operand2 conversion failed
        free_bigint(&num1);                         // Free allocated memory
        return FAILURE;
    }

    printf("\nOperand 1 : ");
    print_bigint(&num1);            // Display first operand

    printf("Operand 2 : ");
    print_bigint(&num2);            // Display second operand

    printf("\nOperation : %c\n", operator); // Display selected operator

    switch (operator)
    {
        case '+':
        {
            addition(&result, &num1, &num2); // Perform addition

            printf("\nResult : ");
            print_bigint(&result);           // Display result
            break;
        }

        case '-':
        {
            subtraction(&result, &num1, &num2); // Perform subtraction

            printf("\nResult : ");
            print_bigint(&result);              // Display result
            break;
        }

        case 'x':
        case '*':
        {
            multiplication(&result, &num1, &num2); // Perform multiplication

            printf("\nResult : ");
            print_bigint(&result);                 // Display result
            break;
        }

        case '/':
        {
            if (is_zero(&num2))
            {
                display_error("Division by zero is not allowed"); // Division validation
                break;
            }

            division(&result, &num1, &num2); // Perform division

            printf("\nResult : ");
            print_bigint(&result);           // Display result
            break;
        }

        default:
        {
            display_error("Invalid Operator"); // Invalid operator entered
            break;
        }
    }

    /* Free memory */
    free_bigint(&num1);      // Free first operand
    free_bigint(&num2);      // Free second operand
    free_bigint(&result);    // Free result list

    return SUCCESS;          // Program executed successfully
}