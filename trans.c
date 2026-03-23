#include <stdio.h>
#include <stdlib.h>
#include <string.h>   // NEW

// structure
struct clientData
{
    unsigned int acctNum;
    char lastName[15];
    char firstName[10];
    char password[20];   // NEW
    double balance;
};

// function prototypes
unsigned int enterChoice(void);
void textFile(FILE *readPtr);
void updateRecord(FILE *fPtr);
void newRecord(FILE *fPtr);
void deleteRecord(FILE *fPtr);
void changePassword(FILE *fPtr);   // NEW

int main()
{
    FILE *cfPtr;
    unsigned int choice;

    // FILE OPEN FIX (NEW)
    if ((cfPtr = fopen("credit.dat", "rb+")) == NULL)
    {
        cfPtr = fopen("credit.dat", "wb+");   // create file

        if (cfPtr == NULL)
        {
            printf("File could not be created.\n");
            exit(1);
        }

        // initialize 100 empty records (NEW)
        struct clientData blank = {0, "", "", "", 0.0};

        for (int i = 0; i < 100; i++)
        {
            fwrite(&blank, sizeof(struct clientData), 1, cfPtr);
        }

        rewind(cfPtr);
    }

    while ((choice = enterChoice()) != 6)   // MODIFIED
    {
        switch (choice)
        {
        case 1:
            textFile(cfPtr);
            break;

        case 2:
            updateRecord(cfPtr);
            break;

        case 3:
            newRecord(cfPtr);
            break;

        case 4:
            deleteRecord(cfPtr);
            break;

        case 5:   // NEW
            changePassword(cfPtr);
            break;

        default:
            printf("Invalid choice\n");
        }
    }

    fclose(cfPtr);
}

// text file creation
void textFile(FILE *readPtr)
{
    FILE *writePtr;
    struct clientData client = {0, "", "", "", 0.0};

    if ((writePtr = fopen("accounts.txt", "w")) == NULL)
    {
        printf("File could not be opened.\n");
    }
    else
    {
        rewind(readPtr);

        fprintf(writePtr, "%-6s%-16s%-11s%10s\n",
                "Acct", "Last Name", "First Name", "Balance");

        while (fread(&client, sizeof(struct clientData), 1, readPtr))
        {
            if (client.acctNum != 0)
            {
                fprintf(writePtr, "%-6d%-16s%-11s%10.2f\n",
                        client.acctNum,
                        client.lastName,
                        client.firstName,
                        client.balance);
            }
        }

        fclose(writePtr);
    }
}

// update balance
void updateRecord(FILE *fPtr)
{
    unsigned int account;
    double transaction;
    struct clientData client = {0, "", "", "", 0.0};

    printf("Enter account number: ");
    scanf("%u", &account);

    fseek(fPtr, (account - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&client, sizeof(struct clientData), 1, fPtr);

    if (client.acctNum == 0)
    {
        printf("Account not found\n");
    }
    else
    {
        printf("Balance: %.2f\n", client.balance);

        printf("Enter amount (+ deposit / - withdraw): ");
        scanf("%lf", &transaction);

        client.balance += transaction;

        fseek(fPtr, -sizeof(struct clientData), SEEK_CUR);
        fwrite(&client, sizeof(struct clientData), 1, fPtr);
    }
}

// delete record
void deleteRecord(FILE *fPtr)
{
    struct clientData client;
    struct clientData blank = {0, "", "", "", 0.0};

    unsigned int account;

    printf("Enter account number to delete: ");
    scanf("%u", &account);

    fseek(fPtr, (account - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&client, sizeof(struct clientData), 1, fPtr);

    if (client.acctNum == 0)
    {
        printf("Account not found\n");
    }
    else
    {
        fseek(fPtr, (account - 1) * sizeof(struct clientData), SEEK_SET);
        fwrite(&blank, sizeof(struct clientData), 1, fPtr);

        printf("Account deleted\n");
    }
}

// create new record
void newRecord(FILE *fPtr)
{
    struct clientData client = {0, "", "", "", 0.0};
    unsigned int account;

    printf("Enter account number: ");
    scanf("%u", &account);

    fseek(fPtr, (account - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&client, sizeof(struct clientData), 1, fPtr);

    if (client.acctNum != 0)
    {
        printf("Account already exists\n");
    }
    else
    {
        printf("Enter lastname firstname password balance:\n");
        scanf("%14s%9s%19s%lf",
              client.lastName,
              client.firstName,
              client.password,   // NEW
              &client.balance);

        client.acctNum = account;

        fseek(fPtr, (account - 1) * sizeof(struct clientData), SEEK_SET);
        fwrite(&client, sizeof(struct clientData), 1, fPtr);

        printf("Account created\n");
    }
}

// NEW: change password
void changePassword(FILE *fPtr)
{
    unsigned int account;
    char oldPass[20], newPass[20];

    struct clientData client = {0, "", "", "", 0.0};

    printf("Enter account number: ");
    scanf("%u", &account);

    fseek(fPtr, (account - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&client, sizeof(struct clientData), 1, fPtr);

    if (client.acctNum == 0)
    {
        printf("Account not found\n");
        return;
    }

    printf("Enter old password: ");
    scanf("%19s", oldPass);

    if (strcmp(client.password, oldPass) != 0)
    {
        printf("Wrong password\n");
        return;
    }

    printf("Enter new password: ");
    scanf("%19s", newPass);

    strcpy(client.password, newPass);

    fseek(fPtr, -sizeof(struct clientData), SEEK_CUR);
    fwrite(&client, sizeof(struct clientData), 1, fPtr);

    printf("Password changed successfully\n");
}

// menu
unsigned int enterChoice(void)
{
    unsigned int choice;

    printf("\n1. Store to text file\n");
    printf("2. Update account\n");
    printf("3. Add account\n");
    printf("4. Delete account\n");
    printf("5. Change password\n");   // NEW
    printf("6. Exit\n");
    printf("Enter choice: ");

    scanf("%u", &choice);
    return choice;
}
