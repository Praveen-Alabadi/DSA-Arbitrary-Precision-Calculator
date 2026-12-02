#include "calculator.h"

STATUS create_list(calculator** head, calculator** tail,
                   char* str, int *number_sign)
{
    int i = 0;

    // Default sign is positive
    *number_sign = 1;

    // Check negative sign
    if(str[i] == '-')
    {
        *number_sign = -1;
        i++;
    }
    // Check positive sign
    else if(str[i] == '+')
    {
        i++;
    }

    // Sign alone is invalid
    if(str[i] == '\0')
    {
        printf("Error: Invalid number\n");
        return e_failure;
    }

    // Validate digits
    while(str[i] != '\0')
    {
        if(str[i] < '0' || str[i] > '9')
        {
            printf("Error: Invalid number\n");
            return e_failure;
        }

        i++;
    }

    // Reset index to first digit
    i = 0;

    if(str[0] == '-' || str[0] == '+')
        i = 1;

    // Skip leading zeros
    while(str[i] == '0' && str[i + 1] != '\0')
    {
        i++;
    }

    // Create linked list
    while(str[i] != '\0')
    {
        int digit = str[i] - '0';

        if(insert_at_last(head, tail, digit) == e_failure)
        {
            printf("Error: Unable to insert digit\n");
            free_list(head, tail);
            return e_failure;
        }

        i++;
    }

    // Negative zero should become positive zero
    if((*head)->data == 0 && (*head)->next == NULL)
    {
        *number_sign = 1;
    }

    return e_success;
}


STATUS insert_at_last(calculator** head,calculator** tail,int digit)
{
    // Creating the new node
    calculator* new_node = malloc(sizeof(calculator));

    if(new_node == NULL){
        printf("Error: Memory not allocated\n");
        return e_failure;
    }

    //Initializing the new node
    new_node->data = digit;
    new_node->prev = NULL;
    new_node->next = NULL;

    if(*head == NULL){
        *head = new_node;
        *tail = new_node;

        return e_success;
    }

    (*tail)->next = new_node;
    new_node->prev = *tail;
    *tail = new_node;

    return e_success;
}

STATUS insert_at_first(calculator **head, calculator **tail, int digit)
{
    calculator *new_node = malloc(sizeof(calculator));

    if(new_node == NULL)
    {
        return e_failure;
    }

    new_node->data = digit;
    new_node->prev = NULL;
    new_node->next = NULL;

    if(*head == NULL)
    {
        *head = new_node;
        *tail = new_node;
        return e_success;
    }

    new_node->next = *head;
    (*head)->prev = new_node;
    *head = new_node;

    return e_success;
}


void print_list(calculator* head)
{
    if(head == NULL){
        printf("Info: List is empty\n");
        return;
    }

    printf("head -> ");
    while(head)
    {
        printf("%d <-",head->data);

        head = head->next;
        
        if(head)
            printf("> ");
    }
    printf(" tail\n");
}

STATUS addition(calculator *tail1, calculator *tail2, calculator **headR, calculator **tailR)
{
    calculator *temp1 = tail1;
    calculator *temp2 = tail2;

    int sum, digit;
    int carry = 0;

    while(temp1 || temp2)
    {
        if(temp1 && temp2)
        {
            sum = temp1->data + temp2->data + carry;
        }
        else if(temp1 != NULL && temp2 == NULL)
        {
            sum = temp1->data + carry;
        }
        else if(temp1 == NULL && temp2 != NULL)
        {
            sum = temp2->data + carry;
        }

        digit = sum % 10;
        carry = sum / 10;

        if(insert_at_first(headR, tailR, digit) == e_failure)
        {
            return e_failure;
        }

        if(temp1)
            temp1 = temp1->prev;

        if(temp2)
            temp2 = temp2->prev;
    }

    if(carry)
    {
        if(insert_at_first(headR, tailR, carry) == e_failure)
        {
            return e_failure;
        }
    }

    return e_success;
}

int list_compare(calculator *head1, calculator *head2)
{
    int list1_count = 0;
    int list2_count = 0;

    calculator *temp1 = head1;
    calculator *temp2 = head2;

    // Count nodes in List 1
    while(temp1 != NULL)
    {
        list1_count++;
        temp1 = temp1->next;
    }

    // Count nodes in List 2
    while(temp2 != NULL)
    {
        list2_count++;
        temp2 = temp2->next;
    }

    // Compare number of digits
    if(list1_count > list2_count)
        return 1;

    else if(list1_count < list2_count)
        return -1;

    // If digit counts are equal, compare digit by digit
    temp1 = head1;
    temp2 = head2;

    while(temp1 != NULL && temp2 != NULL)
    {
        if(temp1->data > temp2->data)
            return 1;

        else if(temp1->data < temp2->data)
            return -1;

        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return 0;
}

STATUS subtraction(calculator *head1, calculator *tail1,calculator *head2, calculator *tail2,calculator **headR, calculator **tailR,int *sign)
{
    calculator *temp1;
    calculator *temp2;

    int borrow = 0;
    int diff;
    //int flag = 0;

    /* Check which number is bigger */
    if(list_compare(head1, head2) == -1)
    {
        /* Swap operands */
        calculator *tempHead = head1;
        calculator *tempTail = tail1;

        head1 = head2;
        tail1 = tail2;

        head2 = tempHead;
        tail2 = tempTail;

        *sign = 1;

       // flag = 1;
    }

    /* Start subtraction from last digit */
    temp1 = tail1;
    temp2 = tail2;

    while(temp1 != NULL)
    {
        int data1 = temp1->data;
        int data2 = 0;

        if(temp2 != NULL)
        {
            data2 = temp2->data;
        }

        /* Subtract with borrow */
        diff = data1 - borrow - data2;

        if(diff < 0)
        {
            diff = diff + 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        /* Insert result at beginning */
        if(insert_at_first(headR, tailR, diff) == e_failure)
        {
            return e_failure;
        }

        /* Move towards left */
        temp1 = temp1->prev;

        if(temp2 != NULL)
        {
            temp2 = temp2->prev;
        }
    }

    /* Remove leading zeros */
    while(*headR != NULL &&
          (*headR)->data == 0 &&
          (*headR)->next != NULL)
    {
        calculator *temp = *headR;

        *headR = (*headR)->next;
        (*headR)->prev = NULL;

        free(temp);
    }

    /*
     * flag = 1 means original num1 was smaller.
     * The result is therefore negative.
     */

    return e_success;
}

STATUS multiply_by_digit(calculator *tail1, int digit, calculator **headR, calculator **tailR)
{
    calculator *temp = tail1;

    int product;
    int carry = 0;
    int result_digit;

    while(temp != NULL)
    {
        product = temp->data * digit + carry;

        result_digit = product % 10;
        carry = product / 10;

        if(insert_at_first(headR, tailR, result_digit) == e_failure)
        {
            return e_failure;
        }

        temp = temp->prev;
    }

    if(carry != 0)
    {
        if(insert_at_first(headR, tailR, carry) == e_failure)
        {
            return e_failure;
        }
    }

    return e_success;
}

// Multiply remainder by 10 and add the next digit
STATUS multiply_by_10_add_digit(calculator **head,calculator **tail,int digit)
{
    // If remainder list is empty, insert the digit
    if(*head == NULL)
    {
        return insert_at_last(head, tail, digit);
    }

    // If remainder is zero, replace zero with the new digit
    if((*head)->data == 0 && (*head)->next == NULL)
    {
        (*head)->data = digit;
        return e_success;
    }

    // Append the new digit at the end
    return insert_at_last(head, tail, digit);
}


// Division using Long Division Algorithm
STATUS division(calculator *head1, calculator *tail1,
                calculator *head2, calculator *tail2,
                calculator **headQ, calculator **tailQ,
                calculator **headR, calculator **tailR)
{
    // Temporary pointer to traverse the dividend
    calculator *temp;

    // Temporary list to store subtraction result
    calculator *subHead = NULL;
    calculator *subTail = NULL;

    // Variables used in division
    int quotient_digit;
    int sign;
    int quotient_started = 0;

    (void)tail1;

    // Initialize quotient and remainder lists
    *headQ = NULL;
    *tailQ = NULL;
    *headR = NULL;
    *tailR = NULL;

    // Check whether divisor is zero
    if(head2->data == 0 && head2->next == NULL)
    {
        printf("Error: Division by zero is not allowed\n");
        return e_failure;
    }

    // Start traversing dividend from the first digit
    temp = head1;

    while(temp != NULL)
    {
        // Step 1: Bring down the next digit
        // remainder = remainder * 10 + current digit
        if(multiply_by_10_add_digit(headR, tailR, temp->data) == e_failure)
        {
            return e_failure;
        }

        // Initialize current quotient digit
        quotient_digit = 0;

        // Step 2: Subtract divisor while remainder >= divisor
        while(list_compare(*headR, head2) >= 0)
        {
            // Subtract divisor from remainder
            if(subtraction(*headR, *tailR, head2, tail2,&subHead, &subTail, &sign) == e_failure)
            {
                return e_failure;
            }

            // Free old remainder list
            free_list(headR, tailR);

            // Store subtraction result as new remainder
            *headR = subHead;
            *tailR = subTail;

            // Reset temporary pointers
            subHead = NULL;
            subTail = NULL;

            // Count the number of subtractions
            quotient_digit++;
        }

        // Step 3: Insert quotient digit
        // Ignore leading zeros in quotient
        if(quotient_digit != 0 || quotient_started)
        {
            if(insert_at_last(headQ, tailQ, quotient_digit) == e_failure)
            {
                return e_failure;
            }

            quotient_started = 1;
        }

        // Move to next dividend digit
        temp = temp->next;
    }

    // If quotient is zero, insert zero
    if(*headQ == NULL)
    {
        if(insert_at_last(headQ, tailQ, 0) == e_failure)
        {
            return e_failure;
        }
    }

    return e_success;
}


void free_list(calculator **head, calculator **tail)
{
    calculator *temp;

    while(*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }

    *tail = NULL;
}