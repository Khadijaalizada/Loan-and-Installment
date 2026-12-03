#include <stdio.h>

int main()
{
    // Structure to store each customer's information
    struct Customer
    {
        int id;
        char name[50];
        float loanAmount;
        float interestRate;
        int loanMonths;
        float totalRepayment;
        float monthlyInstallment;
        int installmentsPaid;
        int daysUntilDue;
    };

    // Store a maximum of 50 customers
    struct Customer customers[50];
    struct Customer temp;

    int count = 0;
    int choice;
    int searchID;
    int found;
    int i, j;

    float interest;
    float totalPaid;
    float remainingDebt;

    // Repeat the menu until the user chooses Exit
    do
    {
        printf("\n====================================\n");
        printf(" LOAN & INSTALLMENT MANAGEMENT SYSTEM\n");
        printf("====================================\n");
        printf("1. Register New Customer\n");
        printf("2. View All Customers\n");
        printf("3. Record Installment Payment\n");
        printf("4. Sort Customers by Outstanding Balance\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        // OPTION 1: Register a new customer
        if (choice == 1)
        {
            if (count == 50)
            {
                printf("Customer limit reached!\n");
            }
            else
            {
                customers[count].id = 1001 + count;

                printf("\nEnter customer name: ");
                scanf(" %49[^\n]", customers[count].name);

                printf("Enter loan amount: ");
                scanf("%f", &customers[count].loanAmount);

                printf("Enter annual interest rate (%%): ");
                scanf("%f", &customers[count].interestRate);

                printf("Enter repayment period (months): ");
                scanf("%d", &customers[count].loanMonths);

                // Check that the repayment period is positive
                if (customers[count].loanMonths <= 0 ||
                    customers[count].loanAmount <= 0 ||
                    customers[count].interestRate < 0)
                {
                    printf("Please enter valid loan information.\n");
                }
                else
                {
                    // Calculate simple interest
                    interest = customers[count].loanAmount *
                               customers[count].interestRate *
                               customers[count].loanMonths / 1200;

                    // Calculate total repayment and monthly installment
                    customers[count].totalRepayment =
                        customers[count].loanAmount + interest;

                    customers[count].monthlyInstallment =
                        customers[count].totalRepayment /
                        customers[count].loanMonths;

                    // No installments have been paid at registration
                    customers[count].installmentsPaid = 0;

                    // Negative days mean the installment is overdue
                    printf("Days until next installment "
                           "(negative = overdue): ");
                    scanf("%d", &customers[count].daysUntilDue);

                    printf("\nCustomer registered successfully!\n");
                    printf("Customer ID: %d\n", customers[count].id);
                    printf("Total Repayment: %.2f\n",
                           customers[count].totalRepayment);
                    printf("Monthly Installment: %.2f\n",
                           customers[count].monthlyInstallment);

                    count++;
                }
            }
        }

        // OPTION 2: View all registered customers
        else if (choice == 2)
        {
            if (count == 0)
            {
                printf("\nNo customers registered yet.\n");
            }
            else
            {
                for (i = 0; i < count; i++)
                {
                    // Calculate paid amount and remaining debt
                    totalPaid = customers[i].monthlyInstallment *
                                customers[i].installmentsPaid;

                    remainingDebt = customers[i].totalRepayment -
                                    totalPaid;

                    printf("\n------------------------------\n");
                    printf("Customer ID: %d\n", customers[i].id);
                    printf("Name: %s\n", customers[i].name);
                    printf("Loan Amount: %.2f\n",
                           customers[i].loanAmount);
                    printf("Interest Rate: %.2f%%\n",
                           customers[i].interestRate);
                    printf("Total Repayment: %.2f\n",
                           customers[i].totalRepayment);
                    printf("Monthly Installment: %.2f\n",
                           customers[i].monthlyInstallment);
                    printf("Installments Paid: %d\n",
                           customers[i].installmentsPaid);
                    printf("Unpaid Installments: %d\n",
                           customers[i].loanMonths -
                           customers[i].installmentsPaid);
                    printf("Total Paid: %.2f\n", totalPaid);
                    printf("Remaining Debt: %.2f\n", remainingDebt);

                    // Show the customer's payment status
                    if (customers[i].installmentsPaid ==
                        customers[i].loanMonths)
                    {
                        printf("Payment Status: Completed\n");
                    }
                    else if (customers[i].daysUntilDue < 0)
                    {
                        printf("Payment Status: Overdue\n");
                    }
                    else if (customers[i].daysUntilDue <= 7)
                    {
                        printf("Payment Status: Due Soon\n");
                    }
                    else
                    {
                        printf("Payment Status: On Time\n");
                    }

                    printf("------------------------------\n");
                }
            }
        }

        // OPTION 3: Record one installment payment
        else if (choice == 3)
        {
            printf("\nEnter Customer ID: ");
            scanf("%d", &searchID);

            found = 0;

            // Find the customer by ID
            for (i = 0; i < count; i++)
            {
                if (customers[i].id == searchID)
                {
                    found = 1;

                    if (customers[i].installmentsPaid >=
                        customers[i].loanMonths)
                    {
                        printf("All installments are already paid.\n");
                    }
                    else
                    {
                        // Add one paid installment
                        customers[i].installmentsPaid++;

                        printf("\nPayment recorded successfully!\n");

                        // Ask for the next due date if debt remains
                        if (customers[i].installmentsPaid <
                            customers[i].loanMonths)
                        {
                            printf("Days until next installment "
                                   "(negative = overdue): ");
                            scanf("%d", &customers[i].daysUntilDue);
                        }
                        else
                        {
                            printf("Loan completed successfully!\n");
                        }

                        totalPaid = customers[i].monthlyInstallment *
                                    customers[i].installmentsPaid;

                        remainingDebt = customers[i].totalRepayment -
                                        totalPaid;

                        printf("Total Paid: %.2f\n", totalPaid);
                        printf("Remaining Debt: %.2f\n", remainingDebt);
                    }

                    break;
                }
            }

            if (found == 0)
            {
                printf("Customer not found!\n");
            }
        }

        // OPTION 4: Sort customers by highest remaining debt
        else if (choice == 4)
        {
            if (count == 0)
            {
                printf("\nNo customers available to sort.\n");
            }
            else
            {
                // Compare customers and swap them when needed
                for (i = 0; i < count - 1; i++)
                {
                    for (j = i + 1; j < count; j++)
                    {
                        float debt1;
                        float debt2;

                        debt1 = customers[i].totalRepayment -
                                (customers[i].monthlyInstallment *
                                 customers[i].installmentsPaid);

                        debt2 = customers[j].totalRepayment -
                                (customers[j].monthlyInstallment *
                                 customers[j].installmentsPaid);

                        if (debt2 > debt1)
                        {
                            // Swap the complete customer records
                            temp = customers[i];
                            customers[i] = customers[j];
                            customers[j] = temp;
                        }
                    }
                }

                printf("\nCustomers sorted by highest outstanding balance!\n");

                // Display the sorted customers
                for (i = 0; i < count; i++)
                {
                    remainingDebt = customers[i].totalRepayment -
                                    (customers[i].monthlyInstallment *
                                     customers[i].installmentsPaid);

                    printf("%d. ID: %d | Name: %s | Remaining Debt: %.2f\n",
                           i + 1,
                           customers[i].id,
                           customers[i].name,
                           remainingDebt);
                }
            }
        }

        // OPTION 5: Exit the program
        else if (choice == 5)
        {
            printf("\nThank you for using the system!\n");
        }
        else
        {
            printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 5);

    return 0;
}
