#include "calculator.h"
#include <string.h>

int main(int argc, char *argv[])
{
    // First number linked list
    calculator *head1 = NULL;
    calculator *tail1 = NULL;

    // Second number linked list
    calculator *head2 = NULL;
    calculator *tail2 = NULL;

    // Result linked list for addition and subtraction
    calculator *headR = NULL;
    calculator *tailR = NULL;

    // Quotient linked list for division
    calculator *headQ = NULL;
    calculator *tailQ = NULL;

    // Remainder linked list for division
    calculator *headRem = NULL;
    calculator *tailRem = NULL;

    // Used to identify the negative subtraction result
    int sign = 0;

    // Store the signs of the input numbers
    int sign1 = 1;
    int sign2 = 1;

    // Store the operation success or failure status
    STATUS status = e_success;

    // Check whether the correct number of arguments is provided
    // Example: ./calculator 123 + 456
    if(argc != 4)
    {
        printf("Usage: ./calculator num1 operator num2\n");
        return e_failure;
    }

    // Convert the first input number into a linked list
    if(create_list(&head1, &tail1, argv[1], &sign1) == e_failure)
    {
        free_list(&head1, &tail1);
        return e_failure;
    }

    // Convert the second input number into a linked list
    if(create_list(&head2, &tail2, argv[3], &sign2) == e_failure)
    {
        free_list(&head1, &tail1);
        free_list(&head2, &tail2);
        return e_failure;
    }

    // Display the first input number
    printf("First Number:\n");
    print_list(head1);

    // Display the second input number
    printf("Second Number:\n");
    print_list(head2);


    // ================= ADDITION =================

    // Check whether the operator is addition
    if(strcmp(argv[2], "+") == 0)
    {
        printf("Addition Result:\n");

        // If both numbers have the same sign, add their absolute values
        if(sign1 == sign2)
        {
            if(addition(tail1, tail2, &headR, &tailR) == e_failure)
            {
                printf("Addition failed\n");
                status = e_failure;
                goto cleanup;
            }

            // If both input numbers are negative, result is negative
            if(sign1 == -1 &&
               !(headR->data == 0 && headR->next == NULL))
            {
                printf("-");
            }
        }
        else
        {
            // Different signs require subtraction of absolute values
            if(subtraction(head1, tail1, head2, tail2,
                           &headR, &tailR, &sign) == e_failure)
            {
                printf("Addition failed\n");
                status = e_failure;
                goto cleanup;
            }

            // Print negative sign when the subtraction result is negative
            if(sign == 0 &&
               !(headR->data == 0 && headR->next == NULL))
            {
                printf("-");
            }
        }

        // Display the final addition result
        print_list(headR);
    }


    // ================= SUBTRACTION =================

    // Check whether the operator is subtraction
    else if(strcmp(argv[2], "-") == 0)
    {
        printf("Subtraction Result:\n");

        // Different signs require addition of absolute values
        if(sign1 != sign2)
        {
            if(addition(tail1, tail2, &headR, &tailR) == e_failure)
            {
                printf("Subtraction failed\n");
                status = e_failure;
                goto cleanup;
            }

            // Result is negative when the first number is negative
            if(sign1 == -1 &&
               !(headR->data == 0 && headR->next == NULL))
            {
                printf("-");
            }
        }
        else
        {
            // Same signs require subtraction of absolute values
            if(subtraction(head1, tail1, head2, tail2,
                           &headR, &tailR, &sign) == e_failure)
            {
                printf("Subtraction failed\n");
                status = e_failure;
                goto cleanup;
            }

            // Reverse the result sign when both input numbers are negative
            if(sign1 == -1)
            {
                sign = (sign == 1) ? 0 : 1;
            }

            // Print negative sign if the result is negative
            if(sign == 1 &&
               !(headR->data == 0 && headR->next == NULL))
            {
                printf("-");
            }
        }

        // Display the final subtraction result
        print_list(headR);
    }


    // ================= MULTIPLICATION =================

    // Check whether the operator is multiplication
    else if(strcmp(argv[2], "*") == 0 || strcmp(argv[2], "x") == 0)
    {
        // Start from the last digit of the second number
        calculator *temp2 = tail2;

        // Store the accumulated multiplication result
        calculator *resultHead = NULL;
        calculator *resultTail = NULL;

        // Count zeros required for each digit's place value
        int zero_count = 0;

        // Process every digit of the second number from right to left
        while(temp2 != NULL)
        {
            // Create a new linked list for the current partial product
            calculator *partialHead = NULL;
            calculator *partialTail = NULL;

            // Multiply the first number by the current digit
            if(multiply_by_digit(tail1, temp2->data,
                                 &partialHead, &partialTail) == e_failure)
            {
                printf("Multiplication failed\n");

                // Free allocated partial product and previous result
                free_list(&partialHead, &partialTail);
                free_list(&resultHead, &resultTail);

                status = e_failure;
                goto cleanup;
            }

            // Add zeros based on the current digit's position
            int count = zero_count;

            while(count > 0)
            {
                // Append one zero to shift the partial product
                if(insert_at_last(&partialHead, &partialTail, 0) == e_failure)
                {
                    printf("Zero insertion failed\n");

                    // Free allocated memory before exiting
                    free_list(&partialHead, &partialTail);
                    free_list(&resultHead, &resultTail);

                    status = e_failure;
                    goto cleanup;
                }

                count--;
            }

            // Display the current partial product
            printf("Partial product for digit %d:\n", temp2->data);
            print_list(partialHead);

            // If this is the first partial product, store it directly
            if(resultHead == NULL)
            {
                resultHead = partialHead;
                resultTail = partialTail;
            }
            else
            {
                // Temporary lists to store the sum of partial products
                calculator *sumHead = NULL;
                calculator *sumTail = NULL;

                // Add the previous result and current partial product
                if(addition(resultTail, partialTail,
                            &sumHead, &sumTail) == e_failure)
                {
                    printf("Addition of partial products failed\n");

                    // Free all temporary and accumulated lists
                    free_list(&sumHead, &sumTail);
                    free_list(&partialHead, &partialTail);
                    free_list(&resultHead, &resultTail);

                    status = e_failure;
                    goto cleanup;
                }

                // Old lists are no longer needed after addition
                free_list(&resultHead, &resultTail);
                free_list(&partialHead, &partialTail);

                // Store the newly calculated sum
                resultHead = sumHead;
                resultTail = sumTail;
            }

            // Move to the next digit on the left
            zero_count++;
            temp2 = temp2->prev;
        }

        // Remove unnecessary leading zeros from the result
        while(resultHead != NULL &&
              resultHead->data == 0 &&
              resultHead->next != NULL)
        {
            calculator *temp = resultHead;

            // Move head to the next node
            resultHead = resultHead->next;
            resultHead->prev = NULL;

            // Delete the old leading-zero node
            free(temp);
        }

        // Update tail pointer after removing leading zeros
        resultTail = resultHead;

        // Traverse to the last node
        while(resultTail != NULL && resultTail->next != NULL)
        {
            resultTail = resultTail->next;
        }

        // Display the final multiplication result
        printf("Multiplication Result:\n");

        // Result is negative when the input signs are different
        if(sign1 != sign2 &&
           !(resultHead->data == 0 && resultHead->next == NULL))
        {
            printf("-");
        }

        print_list(resultHead);

        // Free the final multiplication result
        free_list(&resultHead, &resultTail);
    }


    // ================= DIVISION =================

    // Check whether the operator is division
    else if(strcmp(argv[2], "/") == 0)
    {
        // Perform integer division and calculate quotient and remainder
        if(division(head1, tail1, head2, tail2,
                    &headQ, &tailQ, &headRem, &tailRem) == e_failure)
        {
            printf("Division failed\n");

            // Remember that the operation failed
            status = e_failure;
        }
        else
        {
            // Display the quotient
            printf("Division Quotient:\n");

            // Quotient is negative when input signs are different
            if(sign1 != sign2 &&
               !(headQ->data == 0 && headQ->next == NULL))
            {
                printf("-");
            }

            print_list(headQ);

            // Display the remainder
            printf("Division Remainder:\n");

            // Remainder follows the sign of the first number
            if(sign1 == -1 &&
               !(headRem->data == 0 && headRem->next == NULL))
            {
                printf("-");
            }

            print_list(headRem);
        }
    }


    // ================= INVALID OPERATOR =================

    // Execute when the operator is not supported
    else
    {
        printf("Invalid operator\n");
        status = e_failure;
    }


    // ================= FREE MEMORY =================

cleanup:

    // Free the first input number linked list
    free_list(&head1, &tail1);

    // Free the second input number linked list
    free_list(&head2, &tail2);

    // Free the addition or subtraction result
    free_list(&headR, &tailR);

    // Free the division quotient linked list
    free_list(&headQ, &tailQ);

    // Free the division remainder linked list
    free_list(&headRem, &tailRem);

    // Return success or failure status
    return status;
}