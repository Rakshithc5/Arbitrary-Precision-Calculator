/*====================================================================
    FILE        : list.c
    PROJECT     : Arbitrary Precision Calculator
    DESCRIPTION : Doubly Linked List Operations
====================================================================*/

#include "apc.h"    // Header file containing declarations

/*--------------------------------------------------------------------
    INSERT AT FRONT
--------------------------------------------------------------------*/
Status insert_first(BigInt *list, int data)
{
    Node *new = malloc(sizeof(Node));   // Allocate memory for new node

    if (new == NULL)
        return FAILURE;                 // Memory allocation failed

    new->data = data;                   // Store digit
    new->prev = NULL;                   // First node has no previous node
    new->next = list->head;             // Link to current head

    if (list->head != NULL)
        list->head->prev = new;         // Update previous pointer of old head
    else
        list->tail = new;               // First node becomes tail also

    list->head = new;                   // Update head pointer

    return SUCCESS;                     // Insertion successful
}

/*--------------------------------------------------------------------
    INSERT AT END
--------------------------------------------------------------------*/
Status insert_last(BigInt *list, int data)
{
    Node *new = malloc(sizeof(Node));   // Allocate memory for new node

    if (new == NULL)
        return FAILURE;                 // Memory allocation failed

    new->data = data;                   // Store digit
    new->next = NULL;                   // Last node has no next node
    new->prev = list->tail;             // Link to current tail

    if (list->tail != NULL)
        list->tail->next = new;         // Update next pointer of old tail
    else
        list->head = new;               // First node becomes head also

    list->tail = new;                   // Update tail pointer

    return SUCCESS;                     // Insertion successful
}

/*--------------------------------------------------------------------
    CHECK EMPTY
--------------------------------------------------------------------*/
int is_empty(BigInt *list)
{
    return (list->head == NULL);        // Return true if list is empty
}

/*--------------------------------------------------------------------
    PRINT BIG INTEGER
--------------------------------------------------------------------*/
void print_bigint(BigInt *list)
{
    Node *temp = list->head;            // Start from first digit

    if (list->sign == -1 && !is_zero(list))
        printf("-");                    // Print negative sign

    while (temp)
    {
        printf("%d", temp->data);       // Print each digit
        temp = temp->next;              // Move to next digit
    }

    printf("\n");                       // Move to next line
}

/*--------------------------------------------------------------------
    FREE COMPLETE LIST
--------------------------------------------------------------------*/
void free_bigint(BigInt *list)
{
    Node *temp;                         // Temporary pointer

    while (list->head)
    {
        temp = list->head;              // Store current node
        list->head = list->head->next;  // Move head forward
        free(temp);                     // Free node memory
    }

    list->tail = NULL;                  // Reset tail pointer
}

/*--------------------------------------------------------------------
    CREATE BIGINT FROM STRING
--------------------------------------------------------------------*/
Status create_bigint(BigInt *num, char *str)
{
    int i = 0;                          // String index

    if (str[0] == '-')
    {
        num->sign = -1;                 // Negative number
        i = 1;                          // Skip sign character
    }
    else
    {
        num->sign = 1;                  // Positive number
    }

    for (; str[i] != '\0'; i++)
    {
        insert_last(num, str[i] - '0'); // Convert character to digit
    }

    return SUCCESS;                     // Conversion successful
}

/*--------------------------------------------------------------------
    COPY BIGINT
--------------------------------------------------------------------*/
void copy_bigint(BigInt *dest, BigInt *src)
{
    Node *temp = src->head;             // Start from source head

    free_bigint(dest);                  // Clear destination list

    dest->sign = src->sign;             // Copy sign

    while (temp)
    {
        insert_last(dest, temp->data);  // Copy each digit
        temp = temp->next;              // Move to next digit
    }
}

/*--------------------------------------------------------------------
    REMOVE LEADING ZEROS
--------------------------------------------------------------------*/
void trim_leading_zeros(BigInt *num)
{
    Node *temp;                         // Temporary pointer

    while (num->head &&
           num->head->data == 0 &&
           num->head != num->tail)
    {
        temp = num->head;               // Store leading zero node

        num->head = num->head->next;    // Move head forward
        num->head->prev = NULL;         // Update previous pointer

        free(temp);                     // Delete leading zero
    }

    if (num->head == NULL)
    {
        insert_last(num, 0);            // Ensure at least one digit exists
    }
}

/*--------------------------------------------------------------------
    DISPLAY BANNER
--------------------------------------------------------------------*/
void display_banner(void)
{
    printf("\n");                       // Blank line
    printf("=========================================\n"); // Top border
    printf("   ARBITRARY PRECISION CALCULATOR\n");         // Title
    printf("=========================================\n"); // Bottom border
}

/*--------------------------------------------------------------------
    DISPLAY ERROR
--------------------------------------------------------------------*/
void display_error(const char *msg)
{
    printf("ERROR : %s\n", msg);        // Print error message
}