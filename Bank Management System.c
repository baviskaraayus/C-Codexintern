#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account {
    char name[50];
    int acc_no;
    float balance;
};

void createAccount(FILE *fp) {
    struct Account a;
    printf("Enter Name: ");
    scanf("%s", a.name);
    printf("Enter Account Number: ");
    scanf("%d", &a.acc_no);
    a.balance = 0.0;
    fwrite(&a, sizeof(struct Account), 1, fp);
    printf("Account created successfully!\n");
}

void deposit(FILE *fp) {
    int acc; float amt;
    struct Account a;
    printf("Enter Account Number: ");
    scanf("%d", &acc);
    printf("Enter Amount to Deposit: ");
    scanf("%f", &amt);
    rewind(fp);
    while (fread(&a, sizeof(struct Account), 1, fp)) {
        if (a.acc_no == acc) {
            a.balance += amt;
            fseek(fp, -sizeof(struct Account), SEEK_CUR);
            fwrite(&a, sizeof(struct Account), 1, fp);
            printf("Deposit successful! New Balance: %.2f\n", a.balance);
            return;
        }
    }
    printf("Account not found.\n");
}

void withdraw(FILE *fp) {
    int acc; float amt;
    struct Account a;
    printf("Enter Account Number: ");
    scanf("%d", &acc);
    printf("Enter Amount to Withdraw: ");
    scanf("%f", &amt);
    rewind(fp);
    while (fread(&a, sizeof(struct Account), 1, fp)) {
        if (a.acc_no == acc) {
            if (a.balance >= amt) {
                a.balance -= amt;
                fseek(fp, -sizeof(struct Account), SEEK_CUR);
                fwrite(&a, sizeof(struct Account), 1, fp);
                printf("Withdrawal successful! New Balance: %.2f\n", a.balance);
            } else {
                printf("Insufficient funds!\n");
            }
            return;
        }
    }
    printf("Account not found.\n");
}

void checkBalance(FILE *fp) {
    int acc;
    struct Account a;
    printf("Enter Account Number: ");
    scanf("%d", &acc);
    rewind(fp);
    while (fread(&a, sizeof(struct Account), 1, fp)) {
        if (a.acc_no == acc) {
            printf("Account: %d | Name: %s | Balance: %.2f\n", a.acc_no, a.name, a.balance);
            return;
        }
    }
    printf("Account not found.\n");
}

void listAccounts(FILE *fp) {
    struct Account a;
    rewind(fp);
    printf("\n--- Account List ---\n");
    while (fread(&a, sizeof(struct Account), 1, fp)) {
        printf("Acc No: %d | Name: %s | Balance: %.2f\n", a.acc_no, a.name, a.balance);
    }
}

int main() {
    FILE *fp = fopen("accounts.dat", "rb+");
    if (!fp) fp = fopen("accounts.dat", "wb+");
    if (!fp) {
        printf("Error opening file!\n");
        return 1;
    }

    int choice;
    while (1) {
        printf("\n===== Bank Management =====\n");
        printf("1. Create Account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Check Balance\n");
        printf("5. List Accounts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(fp); break;
            case 2: deposit(fp); break;
            case 3: withdraw(fp); break;
            case 4: checkBalance(fp); break;
            case 5: listAccounts(fp); break;
            case 6: fclose(fp); printf("Exiting...\n"); exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}