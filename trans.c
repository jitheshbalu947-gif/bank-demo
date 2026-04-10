#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define DATA_FILE "credit.dat"
#define TEXT_FILE "accounts.txt"

// structure
typedef struct
{
    unsigned int acctNum;
    char lastName[15];
    char firstName[10];
    double balance;
} clientData;

// function prototypes
unsigned int enterChoice(void);
void textFile(FILE *readPtr);
void updateRecord(FILE *fPtr);
void newRecord(FILE *fPtr);
void deleteRecord(FILE *fPtr);
void searchRecord(FILE *fPtr);
void displayAll(FILE *fPtr);

// -------------------------------------------------

int main(void)
{
    FILE *cfPtr;
    unsigned int choice;

    // 🔐 Password system
    char password[20];
    printf("Enter system password: ");
    scanf("%s", password);

    if (strcmp(password, "admin123") != 0)
    {
        printf("Access denied!\n");
        return 0;
    }

    // open file
    cfPtr = fopen(DATA_FILE, "rb+");

    // if file doesn't exist, create it
    if (cfPtr == NULL)
    {
        cfPtr = fopen(DATA_FILE, "wb+");
        if (cfPtr == NULL)
        {
            puts("File could not be created.");
            return EXIT_FAILURE;
        }

        // initialize file with blank records
        clientData blank = {0, "", "", 0.0};
        for (int i = 0; i < MAX_ACCOUNTS; i++)
        {
            fwrite(&blank, sizeof(clientData), 1, cfPtr);
        }
    }

    // menu loop
    while ((choice = enterChoice()) != 7)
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
        case 5:
            searchRecord(cfPtr);
            break;
        case 6:
            displayAll(cfPtr);
            break;
        default:
            puts("Invalid choice.");
        }
    }

    fclose(cfPtr);
    return EXIT_SUCCESS;
}

// -------------------------------------------------

unsigned int enterChoice(void)
{
    unsigned int choice;

    printf("\n\n===== MENU =====\n");
    printf("1 - Export accounts to text file\n");
    printf("2 - Update an account\n");
    printf("3 - Add a new account\n");
    printf("4 - Delete an account\n");
    printf("5 - Search account\n");
    printf("6 - Display all accounts\n");
    printf("7 - Exit\n");
    printf("Enter choice: ");

    scanf("%u", &choice);

    return choice;
}

// -------------------------------------------------

void textFile(FILE *readPtr)
{
    FILE *writePtr = fopen(TEXT_FILE, "w");
    clientData client;

    if (!writePtr)
    {
        puts("Text file could not be opened.");
        return;
    }

    rewind(readPtr);

    fprintf(writePtr, "%-6s%-16s%-11s%10s\n",
            "Acct", "Last Name", "First Name", "Balance");

    while (fread(&client, sizeof(clientData), 1, readPtr) == 1)
    {
        if (client.acctNum != 0)
        {
            fprintf(writePtr, "%-6u%-16s%-11s%10.2f\n",
                    client.acctNum,
                    client.lastName,
                    client.firstName,
                    client.balance);
        }
    }

    fclose(writePtr);
    puts("accounts.txt generated successfully.");
}

// -------------------------------------------------

void updateRecord(FILE *fPtr)
{
    unsigned int account;
    double transaction;
    clientData client;

    printf("Enter account to update (1 - %d): ", MAX_ACCOUNTS);
    if (scanf("%u", &account) != 1 || account < 1 || account > MAX_ACCOUNTS)
    {
        puts("Invalid account number.");
        return;
    }

    fseek(fPtr, (account - 1) * sizeof(clientData), SEEK_SET);

    if (fread(&client, sizeof(clientData), 1, fPtr) != 1)
        return;

    if (client.acctNum == 0)
    {
        printf("Account #%u has no information.\n", account);
        return;
    }

    printf("%-6u%-16s%-11s%10.2f\n\n",
           client.acctNum, client.lastName,
           client.firstName, client.balance);

    printf("Enter charge (+) or payment (-): ");
    if (scanf("%lf", &transaction) != 1)
    {
        puts("Invalid amount.");
        return;
    }

    client.balance += transaction;

    fseek(fPtr, -((long)sizeof(clientData)), SEEK_CUR);

    if (fwrite(&client, sizeof(clientData), 1, fPtr) != 1)
    {
        puts("Error updating record.");
        return;
    }

    fflush(fPtr);
    puts("Record updated successfully.");
}

// -------------------------------------------------

void newRecord(FILE *fPtr)
{
    clientData client = {0, "", "", 0.0};
    unsigned int accountNum;

    printf("Enter new account number (1 - %d): ", MAX_ACCOUNTS);
    if (scanf("%u", &accountNum) != 1 || accountNum < 1 || accountNum > MAX_ACCOUNTS)
    {
        puts("Invalid account number.");
        return;
    }

    fseek(fPtr, (accountNum - 1) * sizeof(clientData), SEEK_SET);

    if (fread(&client, sizeof(clientData), 1, fPtr) != 1)
        return;

    if (client.acctNum != 0)
    {
        printf("Account #%u already exists.\n", client.acctNum);
        return;
    }

    printf("Enter lastname firstname balance:\n? ");
    if (scanf("%14s %9s %lf",
              client.lastName,
              client.firstName,
              &client.balance) != 3)
    {
        puts("Invalid input.");
        return;
    }

    client.acctNum = accountNum;

    fseek(fPtr, (accountNum - 1) * sizeof(clientData), SEEK_SET);

    if (fwrite(&client, sizeof(clientData), 1, fPtr) != 1)
    {
        puts("Error writing record.");
        return;
    }

    fflush(fPtr);
    puts("Account created successfully.");
}

// -------------------------------------------------

void deleteRecord(FILE *fPtr)
{
    clientData client;
    clientData blankClient = {0, "", "", 0.0};
    unsigned int accountNum;

    printf("Enter account number to delete (1 - %d): ", MAX_ACCOUNTS);
    if (scanf("%u", &accountNum) != 1 || accountNum < 1 || accountNum > MAX_ACCOUNTS)
    {
        puts("Invalid account number.");
        return;
    }

    fseek(fPtr, (accountNum - 1) * sizeof(clientData), SEEK_SET);

    if (fread(&client, sizeof(clientData), 1, fPtr) != 1)
        return;

    if (client.acctNum == 0)
    {
        printf("Account %u does not exist.\n", accountNum);
        return;
    }

    fseek(fPtr, (accountNum - 1) * sizeof(clientData), SEEK_SET);

    if (fwrite(&blankClient, sizeof(clientData), 1, fPtr) != 1)
    {
        puts("Error deleting record.");
        return;
    }

    fflush(fPtr);
    puts("Account deleted successfully.");
}

// -------------------------------------------------

void searchRecord(FILE *fPtr)
{
    unsigned int account;
    clientData client;

    printf("Enter account number to search: ");
    scanf("%u", &account);

    if (account < 1 || account > MAX_ACCOUNTS)
    {
        puts("Invalid account number.");
        return;
    }

    fseek(fPtr, (account - 1) * sizeof(clientData), SEEK_SET);

    if (fread(&client, sizeof(clientData), 1, fPtr) != 1)
        return;

    if (client.acctNum == 0)
    {
        printf("Account not found.\n");
    }
    else
    {
        printf("\nAccount Found:\n");
        printf("Account No: %u\n", client.acctNum);
        printf("Name: %s %s\n", client.firstName, client.lastName);
        printf("Balance: %.2f\n", client.balance);
    }
}

// -------------------------------------------------

void displayAll(FILE *fPtr)
{
    clientData client;

    rewind(fPtr);

    printf("\nAll Accounts:\n");
    printf("%-6s%-16s%-11s%10s\n",
           "Acct", "Last Name", "First Name", "Balance");

    while (fread(&client, sizeof(clientData), 1, fPtr) == 1)
    {
        if (client.acctNum != 0)
        {
            printf("%-6u%-16s%-11s%10.2f\n",
                   client.acctNum,
                   client.lastName,
                   client.firstName,
                   client.balance);
        }
    }
}