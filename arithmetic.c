/*====================================================================
    FILE        : arithmetic.c
    PROJECT     : Arbitrary Precision Calculator
    DESCRIPTION : Arithmetic Operations
====================================================================*/

#include "apc.h"

/*----------------------------------
    add_magnitude()
----------------------------------*/
void add_magnitude(BigInt *result,
                   BigInt *num1,
                   BigInt *num2)
{
    Node *ptr1 = num1->tail;   // Pointer to last digit of first number
    Node *ptr2 = num2->tail;   // Pointer to last digit of second number

    int sum;                   // Stores digit sum
    int carry = 0;             // Stores carry value

    clear_result(result);      // Clear previous result

    while (ptr1 || ptr2 || carry)
    {
        sum = carry;           // Initialize sum with carry

        if (ptr1)
        {
            sum += ptr1->data; // Add digit from first number
            ptr1 = ptr1->prev; // Move to previous digit
        }

        if (ptr2)
        {
            sum += ptr2->data; // Add digit from second number
            ptr2 = ptr2->prev; // Move to previous digit
        }

        insert_first(result, sum % 10); // Insert result digit

        carry = sum / 10;     // Calculate carry for next iteration
    }

    trim_leading_zeros(result); // Remove leading zeros if any
}
void subtract_magnitude(BigInt *result,
                        BigInt *num1,
                        BigInt *num2)
{
    Node *ptr1 = num1->tail;   // Pointer to last digit of first number
    Node *ptr2 = num2->tail;   // Pointer to last digit of second number

    int borrow = 0;            // Stores borrow value
    int digit1;                // Digit from first number
    int digit2;                // Digit from second number
    int diff;                  // Difference of digits

    clear_result(result);      // Clear previous result

    while (ptr1)
    {
        digit1 = ptr1->data - borrow;      // Apply previous borrow
        digit2 = (ptr2) ? ptr2->data : 0;  // Get digit from second number

        borrow = 0;                        // Reset borrow

        if (digit1 < digit2)
        {
            digit1 += 10;                  // Borrow from next higher digit
            borrow = 1;                    // Set borrow for next iteration
        }

        diff = digit1 - digit2;            // Calculate difference

        insert_first(result, diff);        // Store result digit

        ptr1 = ptr1->prev;                 // Move to previous digit of first number

        if (ptr2)
            ptr2 = ptr2->prev;             // Move to previous digit of second number
    }

    trim_leading_zeros(result);            // Remove leading zeros
}
/*--------------------------------------------------------------------
    ADDITION
--------------------------------------------------------------------*/
void addition(BigInt *result, BigInt *num1, BigInt *num2)
{
    if (num1->sign == num2->sign)      // If both numbers have same sign
    {
        add_magnitude(result, num1, num2); // Add magnitudes
        result->sign = num1->sign;         // Result sign remains same
    }
    else
    {
       if (compare_bigint(num1, num2) >= 0) // Compare magnitudes
       {
           subtract_magnitude(result, num1, num2); // Larger - smaller
           result->sign = num1->sign;              // Result takes larger number's sign
       }
       else
       {
           subtract_magnitude(result, num2, num1); // Larger - smaller
           result->sign = num2->sign;              // Result takes larger number's sign
       }
    }
}
/*--------------------------------------------------------------------
    SUBTRACTION
    ASSUMPTION:
        Larger number - Smaller number
--------------------------------------------------------------------*/
void subtraction(BigInt *result,
                 BigInt *num1,
                 BigInt *num2)
{
    BigInt temp = {NULL, NULL};    // Temporary BigInt to store copy of num2

    copy_bigint(&temp, num2);      // Copy second operand

    temp.sign *= -1;               // Change sign of copied number

    addition(result, num1, &temp); // Perform subtraction as addition

    free_bigint(&temp);            // Free temporary BigInt memory
}

/*--------------------------------------------------------------------
    MULTIPLY BY SINGLE DIGIT
--------------------------------------------------------------------*/
static void multiply_digit(BigInt *result,
                           BigInt *num,
                           int digit)
{
    Node *ptr = num->tail;         // Pointer to last digit of number

    int carry = 0;                 // Stores carry value
    int product;                   // Stores intermediate product

    clear_result(result);          // Clear previous result

    while (ptr || carry)
    {
        product = carry;           // Initialize product with carry

        if (ptr)
        {
            product += ptr->data * digit; // Multiply digit and add carry
            ptr = ptr->prev;              // Move to previous digit
        }

        insert_first(result, product % 10); // Store current digit

        carry = product / 10;              // Calculate carry
    }

    trim_leading_zeros(result);    // Remove leading zeros
}

/*--------------------------------------------------------------------
    APPEND ZEROS
--------------------------------------------------------------------*/
static void append_zeros(BigInt *num, int count)
{
    while (count--)
    {
        insert_last(num, 0);       // Append zero at end for place value shift
    }
}

/*--------------------------------------------------------------------
    MULTIPLICATION
--------------------------------------------------------------------*/
void multiplication(BigInt *result,
                    BigInt *num1,
                    BigInt *num2)
{
    Node *ptr2 = num2->tail;       // Pointer to multiplier digits

    BigInt partial = {NULL, NULL}; // Stores partial product
    BigInt temp = {NULL, NULL};    // Stores temporary sum

    int zeros = 0;                 // Number of zeros to append

    clear_result(result);          // Clear previous result
    insert_last(result, 0);        // Initialize result to zero

    while (ptr2)
    {
        multiply_digit(&partial, num1, ptr2->data); // Multiply by one digit

        append_zeros(&partial, zeros);              // Shift according to position

        clear_result(&temp);                        // Clear temporary result

        addition(&temp, result, &partial);          // Add partial product

        clear_result(result);                       // Clear old result
        copy_bigint(result, &temp);                 // Copy updated result

        free_bigint(&partial);                      // Free partial product list
        free_bigint(&temp);                         // Free temporary list

        zeros++;                                    // Increase place value
        ptr2 = ptr2->prev;                          // Move to next digit
    }

    trim_leading_zeros(result);                     // Remove leading zeros
    result->sign = num1->sign * num2->sign;        // Determine result sign
}

/*--------------------------------------------------------------------
    DIVISION
    Repeated subtraction method
--------------------------------------------------------------------*/
void division(BigInt *result,
              BigInt *num1,
              BigInt *num2)
{
    BigInt dividend = {NULL, NULL}; // Stores positive copy of dividend
    BigInt divisor  = {NULL, NULL}; // Stores positive copy of divisor
    BigInt temp     = {NULL, NULL}; // Temporary BigInt for subtraction result

    clear_result(result);           // Clear previous result

    if (is_zero(num2))
    {
        printf("ERROR : Division by zero\n"); // Handle divide-by-zero error
        return;
    }

    /* Create positive copies */
    copy_bigint(&dividend, num1);   // Copy dividend
    copy_bigint(&divisor, num2);    // Copy divisor

    dividend.sign = 1;              // Make dividend positive
    divisor.sign  = 1;              // Make divisor positive

    insert_last(result, 0);         // Initialize quotient as zero
    result->sign = 1;               // Set temporary positive sign

    while (compare_bigint(&dividend, &divisor) >= 0)
    {
        clear_result(&temp);        // Clear temporary result

        subtraction(&temp, &dividend, &divisor); // Repeated subtraction

        free_bigint(&dividend);     // Free old dividend
        copy_bigint(&dividend, &temp); // Update dividend

        increment_bigint(result);   // Increment quotient
    }

    trim_leading_zeros(result);     // Remove leading zeros

    /* Set final sign */
    result->sign = num1->sign * num2->sign; // Determine quotient sign

    free_bigint(&dividend);         // Free dividend copy
    free_bigint(&divisor);          // Free divisor copy
    free_bigint(&temp);             // Free temporary BigInt
}