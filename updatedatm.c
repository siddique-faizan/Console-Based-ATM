#include <stdio.h>

#define CORRECT_PIN 0000

int authenticate(void);
void checkBalance(float balance);
float deposit(float balance);
float withdraw(float balance);

int main(void)
{
    int choice;
    float balance = 0;
    
    printf("Welcome to your Automated Teller Machine!\n");

    // Authenticate user before proceeding
    if (!authenticate())
    {
        printf("Authentication failed. Exiting program.\n");
        return 0;
    }

    while (1)
    {
        printf("\n------------------------\n");
        printf("1. Check Balance\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Exit\n");
        printf("--------------------------\n");
        printf("Select an option: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Please enter a number.\n");
            while (getchar() != '\n'); // Clear invalid input
            continue;
        }

        switch (choice)
        {
            case 1:
                checkBalance(balance);
                break;
            case 2:
                balance = deposit(balance);
                break;
            case 3:
                balance = withdraw(balance);
                break;
            case 4:
                printf("\nThank you for using the ATM. Goodbye!\n");
                return 0;
            default:
                printf("\nInvalid option. Please try again.\n");
        }
    }

    return 0;
}

// Authenticate the user using PIN
int authenticate(void)
{
    int pin, attempts = 0;
    while (attempts < 3)
    {
        printf("Enter your 4-digit PIN: ");
        if (scanf("%d", &pin) != 1)
        {
            while (getchar() != '\n'); // Clear invalid input
            printf("Invalid input. Try again.\n");
            attempts++;
            continue;
        }
        if (pin == CORRECT_PIN)
        {
            printf("Authentication successful!\n");
            return 1;
        }
        else
        {
            printf("Incorrect PIN. Try again.\n");
            attempts++;
        }
    }
    return 0; // Failed authentication
}

// Display current balance
void checkBalance(float balance)
{
    printf("\nYour current balance is: €%.2f\n", balance);
}

// Deposit money
float deposit(float balance)
{
    float amount;
    printf("\nEnter amount to deposit: €");
    if (scanf("%f", &amount) != 1 || amount <= 0)
    {
        while (getchar() != '\n');
        printf("Invalid deposit amount.\n");
        return balance;
    }
    balance += amount;
    printf("Deposit successful! New balance: €%.2f\n", balance);
    return balance;
}

// Withdraw money
float withdraw(float balance)
{
    float amount;
    printf("\nEnter amount to withdraw: €");
    if (scanf("%f", &amount) != 1 || amount <= 0)
    {
        while (getchar() != '\n');
        printf("Invalid withdrawal amount.\n");
        return balance;
    }
    if (amount > balance)
    {
        printf("Insufficient funds.\n");
        return balance;
    }
    balance -= amount;
    printf("Withdrawal successful! New balance: €%.2f\n", balance);
    return balance;
}