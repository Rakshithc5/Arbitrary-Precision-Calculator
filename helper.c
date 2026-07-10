/*====================================================================
    FILE        : helper.c
    PROJECT     : Arbitrary Precision Calculator
    DESCRIPTION : Helper Functions
====================================================================*/

#include "apc.h"    // Header file containing declarations

/*--------------------------------------------------------------------
    COMPARE TWO BIG INTEGERS

    RETURN:
        1  -> num1 > num2
        0  -> num1 == num2
       -1  -> num1 < num2
--------------------------------------------------------------------*/
int compare_bigint(BigInt *num1, BigInt *num2)
{
    Node *temp1;     // Traverses first number
    Node *temp2;     // Traverses second number

    int len1 = 0;    // Length of first number
    int len2 = 0;    // Length of second number

    temp1 = num1->head;  // Start from first digit
    temp2 = num2->head;  // Start from first digit

    while (temp1)
    {
        len1++;              // Count digits in first number
        temp1 = temp1->next;
    }

    while (temp2)
    {
        len2++;              // Count digits in second number
        temp2 = temp2->next;
    }

    if (len1 > len2)
        return 1;            // First number is larger

    if (len1 < len2)
        return -1;           // Second number is larger

    temp1 = num1->head;      // Reset pointer
    temp2 = num2->head;      // Reset pointer

    while (temp1 && temp2)
    {
        if (temp1->data > temp2->data)
            return 1;        // First number is larger

        if (temp1->data < temp2->data)
            return -1;       // Second number is larger

        temp1 = temp1->next; // Move to next digit
        temp2 = temp2->next; // Move to next digit
    }

    return 0;                // Numbers are equal
}

/*--------------------------------------------------------------------
    INCREMENT BIG INTEGER BY 1

    Example:
        999 -> 1000
--------------------------------------------------------------------*/
void increment_bigint(BigInt *num)
{
    Node *temp;          // Traverses digits from end
    int carry = 1;       // Initial carry for increment
    int sum;             // Stores digit sum

    if (num == NULL)
        return;          // Invalid input

    if (num->head == NULL)
    {
        insert_last(num, 1); // Create number 1
        return;
    }

    temp = num->tail;    // Start from least significant digit

    while (temp && carry)
    {
        sum = temp->data + carry; // Add carry

        temp->data = sum % 10;    // Store updated digit
        carry = sum / 10;         // Calculate new carry

        temp = temp->prev;        // Move left
    }

    if (carry)
    {
        insert_first(num, carry); // Insert remaining carry
    }
}

/*--------------------------------------------------------------------
    GET LENGTH OF BIG INTEGER
--------------------------------------------------------------------*/
int bigint_length(BigInt *num)
{
    Node *temp = num->head; // Start from first digit
    int count = 0;          // Digit counter

    while (temp)
    {
        count++;            // Count digit
        temp = temp->next;  // Move to next digit
    }

    return count;           // Return total digits
}

/*--------------------------------------------------------------------
    CHECK WHETHER BIG INTEGER IS ZERO
--------------------------------------------------------------------*/
int is_zero(BigInt *num)
{
    Node *temp;             // Traversal pointer

    if (num == NULL || num->head == NULL)
        return 1;           // Empty number treated as zero

    temp = num->head;       // Start traversal

    while (temp)
    {
        if (temp->data != 0)
            return 0;       // Non-zero digit found

        temp = temp->next;  // Move to next digit
    }

    return 1;               // All digits are zero
}

/*--------------------------------------------------------------------
    CLEAR RESULT LIST
--------------------------------------------------------------------*/
void clear_result(BigInt *result)
{
    if (result)
    {
        free_bigint(result); // Free all nodes in result list
    }
}