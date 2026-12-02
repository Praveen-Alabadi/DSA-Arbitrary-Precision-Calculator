#ifndef CALCULATOR_H
#define CALCULATOR_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>


typedef enum{
    e_success,
    e_failure
}STATUS;

typedef struct calculator{
    int data;
    struct calculator* next;
    struct calculator* prev;
}calculator;


/* To create the list for numbers */

/* To create the list for numbers */
STATUS create_list(calculator** head1, calculator** tail1,char* str, int *number_sign);

/* Insert the element in the last */
STATUS insert_at_last(calculator** head1,calculator** tail1,int digit);

/* Print the list */
void print_list(calculator* head);

/* Addition operation */
STATUS addition(calculator *tail1, calculator *tail2, calculator **headR, calculator **tailR);

STATUS insert_at_first(calculator **head, calculator **tail, int digit);

int list_compare(calculator *head1, calculator *head2);

STATUS subtraction(calculator *head1, calculator *tail1,calculator *head2, calculator *tail2,calculator **headR, calculator **tailR,int *sign);

STATUS multiply_by_digit(calculator *tail1, int digit, calculator **headR, calculator **tailR);

STATUS multiply_by_10_add_digit(calculator **head,calculator **tail,int digit);

STATUS division(calculator *head1, calculator *tail1,calculator *head2, calculator *tail2,calculator **headQ, calculator **tailQ,calculator **headR, calculator **tailR);

void free_list(calculator **head, calculator **tail);

#endif