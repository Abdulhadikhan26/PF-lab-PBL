#include <stdio.h>
#include <string.h>

// Function declarations
int pinVerification();
void checkBalance(float balance);
float deposit(float balance);
float withdraw(float balance, float *dailyWithdrawn);
float fastCash(float balance, float *dailyWithdrawn);
void printReceipt(char type[], float amount, float balance);
void addTransaction(char type[], float amount);
void showHistory();

// Transaction history data
char transactionType[5][20];
float transactionAmount[5];
int transactionCount = 0;

int main() {
    int choice;
    float balance = 0;
    float dailyWithdrawn = 0;

    // PIN verification
    if (!pinVerification()) {
        printf("\nToo many wrong attempts. Card blocked!\n");
        return 0;
    }

    do {
        printf("\n===== ATM MENU =====\n");
        printf("1. Check Balance\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Fast Cash\n");
        printf("5. Transaction History\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                checkBalance(balance);
                break;

            case 2:
                balance = deposit(balance);
                break;

            case 3:
                balance = withdraw(balance, &dailyWithdrawn);
                break;

            case 4:
                balance = fastCash(balance, &dailyWithdrawn);
                break;

            case 5:
                showHistory();
                break;

            case 6:
                printf("\nThank you for using the ATM!\n");
                break;

            default:
                printf("\nInvalid choice!\n");
        }

    } while (choice != 6);

    return 0;
}

// ---------------- FUNCTIONS ----------------

// PIN verification
int pinVerification() {
    int pin, attempts = 0;

    while (attempts < 3) {
        printf("Enter your 4-digit PIN: ");
        scanf("%d", &pin);

        if (pin == 1234) {
            printf("PIN verified successfully!\n");
            return 1;
        } else {
            printf("Wrong PIN!\n");
            attempts++;
        }
    }
    return 0;
}

// Check balance
void checkBalance(float balance) {
    printf("\nCurrent Balance: %.2f\n", balance);
}

// Deposit money
float deposit(float balance) {
    float amount;
    printf("\nEnter amount to deposit: ");
    scanf("%f", &amount);

    if (amount > 0) {
        balance += amount;
        addTransaction("Deposit", amount);
        printReceipt("Deposit", amount, balance);
    } else {
        printf("Invalid amount!\n");
    }
    return balance;
}

// Withdraw money
float withdraw(float balance, float *dailyWithdrawn) {
    float amount;
    printf("\nEnter amount to withdraw: ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("Invalid amount!\n");
    }
    else if (*dailyWithdrawn + amount > 20000) {
        printf("Daily withdrawal limit exceeded!\n");
    }
    else if (amount > balance) {
        printf("Insufficient balance!\n");
    }
    else {
        balance -= amount;
        *dailyWithdrawn += amount;
        addTransaction("Withdraw", amount);
        printReceipt("Withdraw", amount, balance);
    }
    return balance;
}

// Fast cash
float fastCash(float balance, float *dailyWithdrawn) {
    int choice;
    float amount;

    printf("\n--- FAST CASH ---\n");
    printf("1. 500\n2. 1000\n3. 5000\nChoose: ");
    scanf("%d", &choice);

    if (choice == 1) amount = 500;
    else if (choice == 2) amount = 1000;
    else if (choice == 3) amount = 5000;
    else {
        printf("Invalid choice!\n");
        return balance;
    }

    if (*dailyWithdrawn + amount > 50000 || amount > balance) {
        printf("Transaction not allowed!\n");
    } else {
        balance -= amount;
        *dailyWithdrawn += amount;
        addTransaction("Fast Cash", amount);
        printReceipt("Fast Cash", amount, balance);
    }
    return balance;
}

// Receipt printing
void printReceipt(char type[], float amount, float balance) {
    printf("\n----- ATM RECEIPT -----\n");
    printf("Transaction: %s\n", type);
    printf("Amount: %.2f\n", amount);
    printf("Remaining Balance: %.2f\n", balance);
    printf("----------------------\n");
}

// Add transaction to history
void addTransaction(char type[], float amount) {
    if (transactionCount < 5) {
        strcpy(transactionType[transactionCount], type);
        transactionAmount[transactionCount] = amount;
        transactionCount++;
    }
}

// Show transaction history
void showHistory() {
    if (transactionCount == 0) {
        printf("\nNo transactions yet.\n");
        return;
    }

    printf("\n--- TRANSACTION HISTORY ---\n");
    for (int i = 0; i < transactionCount; i++) {
        printf("%d. %s - %.2f\n", i + 1, transactionType[i], transactionAmount[i]);
    }
}


