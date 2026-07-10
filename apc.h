#ifndef APC_H
#define APC_H

/*====================================================================
    HEADER FILE : APC.H
    PROJECT     : Arbitrary Precision Calculator
====================================================================*/

#include <stdio.h>      // Standard input/output functions
#include <stdlib.h>     // Memory allocation functions
#include <string.h>     // String handling functions
#include <ctype.h>      // Character validation functions

/*--------------------------------------------------------------------
    MACROS
--------------------------------------------------------------------*/
#define SUCCESS     1   // Operation successful
#define FAILURE     0   // Operation failed

/*--------------------------------------------------------------------
    STATUS TYPE
--------------------------------------------------------------------*/
typedef enum
{
    FALSE = 0,          // Boolean false value
    TRUE                // Boolean true value
} Status;

/*--------------------------------------------------------------------
    DOUBLY LINKED LIST NODE
--------------------------------------------------------------------*/
typedef struct node
{
    int data;           // Stores a single digit
    struct node *prev;  // Pointer to previous node
    struct node *next;  // Pointer to next node

} Node;

/*--------------------------------------------------------------------
    BIG INTEGER STRUCTURE
--------------------------------------------------------------------*/
typedef struct
{
    Node *head;         // Pointer to first digit node
    Node *tail;         // Pointer to last digit node
    int sign;           // +1 for positive, -1 for negative
} BigInt;

/*--------------------------------------------------------------------
    VALIDATION FUNCTIONS
--------------------------------------------------------------------*/
Status validate_arguments(int argc, char *argv[]); // Validate command line arguments
Status validate_operand(char *str);                // Validate operand string
Status validate_operator(char *op);                // Validate arithmetic operator
Status validate_divisor(BigInt *num);              // Check divisor for division operation

/*--------------------------------------------------------------------
    CONVERSION FUNCTIONS
--------------------------------------------------------------------*/
Status create_bigint(BigInt *num, char *str);      // Convert string to BigInt

/*--------------------------------------------------------------------
    LIST FUNCTIONS
--------------------------------------------------------------------*/
Status insert_first(BigInt *list, int data);       // Insert digit at beginning
Status insert_last(BigInt *list, int data);        // Insert digit at end

void print_bigint(BigInt *list);                   // Display BigInt number
void free_bigint(BigInt *list);                    // Free allocated nodes

int is_empty(BigInt *list);                        // Check if list is empty

/*--------------------------------------------------------------------
    HELPER FUNCTIONS
--------------------------------------------------------------------*/
int compare_bigint(BigInt *num1, BigInt *num2);    // Compare two BigInt values

void trim_leading_zeros(BigInt *num);              // Remove unnecessary leading zeros

void copy_bigint(BigInt *dest, BigInt *src);       // Copy one BigInt to another

void increment_bigint(BigInt *num);                // Increment BigInt by 1

int bigint_length(BigInt *num);                    // Find number of digits

int is_zero(BigInt *num);                          // Check whether number is zero

void clear_result(BigInt *result);                 // Reset result list

/*--------------------------------------------------------------------
    ARITHMETIC FUNCTIONS
--------------------------------------------------------------------*/
void add_magnitude(BigInt *result,
                   BigInt *num1,
                   BigInt *num2);                  // Add magnitudes only

void subtract_magnitude(BigInt *result,
                        BigInt *num1,
                        BigInt *num2);             // Subtract magnitudes only

void addition(BigInt *result,
              BigInt *num1,
              BigInt *num2);                       // Perform addition

void subtraction(BigInt *result,
                 BigInt *num1,
                 BigInt *num2);                    // Perform subtraction

void multiplication(BigInt *result,
                    BigInt *num1,
                    BigInt *num2);                 // Perform multiplication

void division(BigInt *result,
              BigInt *num1,
              BigInt *num2);                       // Perform division

/*--------------------------------------------------------------------
    DISPLAY FUNCTIONS
--------------------------------------------------------------------*/
void display_banner(void);                         // Display project banner

void display_error(const char *msg);              // Display error message

#endif