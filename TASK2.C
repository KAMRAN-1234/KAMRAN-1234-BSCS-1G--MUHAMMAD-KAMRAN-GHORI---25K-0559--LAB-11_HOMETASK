#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TRANS 100

typedef struct {
    char type[20];     
    int amount;
    char date[11];
} Transaction;


typedef struct {
    char accountType[20];  
    int balance;
    int minBalance;
    int interestRate;

    char creationDate[11];
    char lastTransactionDate[11];

    Transaction history[MAX_TRANS];
    int transCount;
} BankAccount;




// Account creation
void createAccount(BankAccount *acc) {

    int typeChoice;
    printf("Select Account Type:\n");
    printf("1. Savings\n");
    printf("2. Current\n");
    printf("3. Fixed Deposit\n");
    scanf("%d", &typeChoice);

    if (typeChoice == 1) {
        strcpy(acc->accountType, "Savings");
        acc->minBalance = 1000;
        acc->interestRate = 4;
    }
    else if (typeChoice == 2) {
        strcpy(acc->accountType, "Current");
        acc->minBalance = 5000;
        acc->interestRate = 0;
    }
    else if (typeChoice == 3) {
        strcpy(acc->accountType, "Fixed Deposit");
        acc->minBalance = 10000;
        acc->interestRate = 7;
    }
    else {
        printf("Invalid account type!\n");
        exit(0);
    }

    printf("Initial deposit (must be >= minimum): ");
    scanf("%d", &acc->balance);

    if (acc->balance < acc->minBalance) {
        printf("Error: Initial deposit is less than required minimum balance!\n");
        exit(0);
    }

    
char temp[10];
    do{
    
    printf("Enetr the current date (DD-MM-YYYY): ");
    scanf("%s",temp);
    if(temp[2] == '-' && temp[5] == '-')break;
    else{
        printf("Invalid date format\n");
    }
    }while(1);

    strcpy(acc->creationDate,temp);

    strcpy(acc->lastTransactionDate, acc->creationDate);

    acc->transCount = 0;

    printf("\n Account created successfully!\n");
}




// Deposit
void deposit(BankAccount *acc) {

    if(acc->transCount >= MAX_TRANS){
        printf("Max transaction has been done\n");
        return;
    }

    strcpy(acc->history[acc->transCount].type,"Deposit");
    int amount;
    printf("Enter deposit amount: ");
    scanf("%d", &amount);

    acc->balance += amount;

    acc->history[acc->transCount].amount=amount;

        
char temp[11];
    do{
    
    printf("Enetr the current date (DD-MM-YYYY): ");
    scanf("%s",temp);
    if(temp[2] == '-' && temp[5] == '-')break;
    else{
        printf("Invalid date format\n");
    }
    }while(1);


    strcpy(acc->history[acc->transCount].date,temp);
    strcpy(acc->lastTransactionDate,temp);

    acc->transCount++;

    printf("Deposit done successfully\n");


    return;

    


}


// Withdraw
void withdraw(BankAccount *acc) {


    if(acc->transCount >= MAX_TRANS){
        printf("Max transaction has been done\n");
        return;
    }

    strcpy(acc->history[acc->transCount].type,"Withdraw");
    int amount;
    printf("Enter the amount to withdraw: ");
    scanf("%d", &amount);

    if(acc->balance - amount < acc->minBalance){
        printf("Your account does not have sufficient amoun to withdraw\n");
        return;
    }

    acc->balance -= amount;

    acc->history[acc->transCount].amount=amount;

        
char temp[11];
    do{
    
    printf("Enetr the current date (DD-MM-YYYY): ");
    scanf("%s",temp);
    if(temp[2] == '-' && temp[5] == '-')break;
    else{
        printf("Invalid date format\n");
    }
    }while(1);


    strcpy(acc->history[acc->transCount].date,temp);
    strcpy(acc->lastTransactionDate,temp);

    acc->transCount++;

    printf("Withdraw done successfully\n");


    return;

}


// Show account details
void showDetails(BankAccount *acc) {
    printf("\n--- ACCOUNT DETAILS ---\n");
    printf("Account Type: %s\n", acc->accountType);
    printf("Balance: %d\n", acc->balance);
    printf("Minimum Balance: %d\n", acc->minBalance);
    printf("Interest Rate: %.d\n", acc->interestRate);
    printf("Created On: %s\n", acc->creationDate);
    printf("Last Transaction: %s\n", acc->lastTransactionDate);

    printf("\n--- TRANSACTION HISTORY ---\n");
    for (int i = 0; i < acc->transCount; i++) {
        printf("%d) %s | Amount: %.d | Date: %s\n",
               i + 1,
               acc->history[i].type,
               acc->history[i].amount,
               acc->history[i].date);
    }
    printf("\n");
}


int main() {
    BankAccount acc;
    

    createAccount(&acc);

    int choice;
    while (1) {
        printf("\n1. Deposit\n2. Withdraw\n3. Show Account Details\n4. Exit\nChoice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: deposit(&acc); break;
            case 2: withdraw(&acc); break;
            case 3: showDetails(&acc); break;
            case 4: exit(0);
            default: printf("Invalid choice!\n");
        }
    }

    return 0;
}
