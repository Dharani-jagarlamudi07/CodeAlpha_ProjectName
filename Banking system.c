#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct account {
    int account_no;
    char name[50];
    float balance;
};

void createAccount();
void deposit();
void withdraw();
void balanceEnquiry();

int main() {
    int choice;
    while(1) {
        printf("\n====== Bank Management System ======\n");
        printf("1. Create Account\n");
        printf("2. Deposit Amount\n");
        printf("3. Withdraw Amount\n");
        printf("4. Balance Enquiry\n");
        printf("5. Exit\n");
        printf("====================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                createAccount();
                break;
            case 2:
                deposit();
                break;
            case 3:
                withdraw();
                break;
            case 4:
                balanceEnquiry();
                break;
            case 5:
                printf("Thank you for using our banking system!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

void createAccount() {
    struct account acc;
    FILE *fp;
    fp = fopen("accounts.dat", "ab");
    if(fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%d", &acc.account_no);
    printf("Enter Name: ");
    scanf("%s", acc.name);
    printf("Enter Initial Balance: ");
    scanf("%f", &acc.balance);

    fwrite(&acc, sizeof(struct account), 1, fp);
    fclose(fp);
    printf("Account created successfully!\n");
}

void deposit() {
    FILE *fp;
    struct account acc;
    int acc_no, found = 0;
    float amount;

    fp = fopen("accounts.dat", "rb+");
    if(fp == NULL) {
        printf("No account records found!\n");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%d", &acc_no);
    while(fread(&acc, sizeof(struct account), 1, fp)) {
        if(acc.account_no == acc_no) {
            printf("Enter amount to deposit: ");
            scanf("%f", &amount);
            acc.balance += amount;
            fseek(fp, -sizeof(struct account), SEEK_CUR);
            fwrite(&acc, sizeof(struct account), 1, fp);
            printf("Amount deposited successfully!\n");
            found = 1;
            break;
        }
    }
    if(!found)
        printf("Account not found!\n");

    fclose(fp);
}

void withdraw() {
    FILE *fp;
    struct account acc;
    int acc_no, found = 0;
    float amount;

    fp = fopen("accounts.dat", "rb+");
    if(fp == NULL) {
        printf("No account records found!\n");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%d", &acc_no);
    while(fread(&acc, sizeof(struct account), 1, fp)) {
        if(acc.account_no == acc_no) {
            printf("Enter amount to withdraw: ");
            scanf("%f", &amount);
            if(amount > acc.balance) {
                printf("Insufficient balance!\n");
            } else {
                acc.balance -= amount;
                fseek(fp, -sizeof(struct account), SEEK_CUR);
                fwrite(&acc, sizeof(struct account), 1, fp);
                printf("Amount withdrawn successfully!\n");
            }
            found = 1;
            break;
        }
    }
    if(!found)
        printf("Account not found!\n");

    fclose(fp);
}

void balanceEnquiry() {
    FILE *fp;
    struct account acc;
    int acc_no, found = 0;

    fp = fopen("accounts.dat", "rb");
    if(fp == NULL) {
        printf("No account records found!\n");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%d", &acc_no);
    while(fread(&acc, sizeof(struct account), 1, fp)) {
        if(acc.account_no == acc_no) {
            printf("\n----- Account Details -----\n");
            printf("Account Number: %d\n", acc.account_no);
            printf("Name: %s\n", acc.name);
            printf("Balance: %.2f\n", acc.balance);
            printf("---------------------------\n");
            found = 1;
            break;
        }
    }
    if(!found)
        printf("Account not found!\n");

    fclose(fp);
}