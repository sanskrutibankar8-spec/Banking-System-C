#include <stdio.h>
#include <stdlib.h>

struct Account {
    int accNo;
    char name[50];
    float balance;
};

void createAccount() {
    FILE *fp = fopen("bank.dat", "ab");
    struct Account a;

    printf("Enter Account Number: ");
    scanf("%d", &a.accNo);

    printf("Enter Account Holder Name: ");
    scanf(" %[^\n]", a.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &a.balance);

    fwrite(&a, sizeof(a), 1, fp);
    fclose(fp);

    printf("\nAccount Created Successfully!\n");
}

void deposit() {
    FILE *fp = fopen("bank.dat", "rb+");
    struct Account a;
    int acc;
    float amount;

    printf("Enter Account Number: ");
    scanf("%d", &acc);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accNo == acc) {
            printf("Enter Deposit Amount: ");
            scanf("%f", &amount);

            a.balance += amount;

            fseek(fp, -sizeof(a), SEEK_CUR);
            fwrite(&a, sizeof(a), 1, fp);

            printf("Deposit Successful!\n");
            fclose(fp);
            return;
        }
    }

    printf("Account Not Found!\n");
    fclose(fp);
}

void withdraw() {
    FILE *fp = fopen("bank.dat", "rb+");
    struct Account a;
    int acc;
    float amount;

    printf("Enter Account Number: ");
    scanf("%d", &acc);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accNo == acc) {

            printf("Enter Withdraw Amount: ");
            scanf("%f", &amount);

            if(amount > a.balance){
                printf("Insufficient Balance!\n");
            }else{
                a.balance -= amount;

                fseek(fp,-sizeof(a),SEEK_CUR);
                fwrite(&a,sizeof(a),1,fp);

                printf("Withdrawal Successful!\n");
            }

            fclose(fp);
            return;
        }
    }

    printf("Account Not Found!\n");
    fclose(fp);
}

void balanceEnquiry() {
    FILE *fp = fopen("bank.dat","rb");
    struct Account a;
    int acc;

    printf("Enter Account Number: ");
    scanf("%d",&acc);

    while(fread(&a,sizeof(a),1,fp)){
        if(a.accNo==acc){
            printf("\nAccount Holder : %s",a.name);
            printf("\nBalance : %.2f\n",a.balance);
            fclose(fp);
            return;
        }
    }

    printf("Account Not Found!\n");
    fclose(fp);
}

int main() {

    int choice;

    while(1){

        printf("\n===== BANK ACCOUNT MANAGEMENT SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Balance Enquiry\n");
        printf("5. Exit\n");

        printf("Enter Choice: ");
        scanf("%d",&choice);

        switch(choice){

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
                printf("Thank You!\n");
                exit(0);

            default:
                printf("Invalid Choice!\n");
        }
    }

    return 0;
}
