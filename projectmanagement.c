#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <conio.h>

struct pets
{
    int id;
    char petName[50];
    char petBreed[50];
    char date[12];
} p;

struct customer
{
    int id;
    char cName[50];
    char cContact[50];
    char petName[50];
    char date[12];
} c;

FILE *fp;

void addPet();
void petList();
void del();
void issuePet();
void issueList();

void clearInputBuffer()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
}

int main()
{
    int ch;

    while (1)
    {
        system("cls");
        printf("<== Pet Store Management System ==>\n");
        printf("1. Add Pet\n");
        printf("2. Pet List\n");
        printf("3. Remove Pet\n");
        printf("4. Sell Pet\n");
        printf("5. Sold Pet List\n");
        printf("0. Exit\n\n");
        printf("Enter your choice: ");

        if (scanf("%d", &ch) != 1)
        {
            ch = -1;
            clearInputBuffer();
        }

        switch (ch)
        {
        case 0:
            exit(0);

        case 1:
            addPet();
            break;

        case 2:
            petList();
            break;

        case 3:
            del();
            break;

        case 4:
            issuePet();
            break;

        case 5:
            issueList();
            break;

        default:
            printf("Invalid Choice...\n\n");
        }
        printf("Press Any Key To Continue...");
        getch();
    }

    return 0;
}

void addPet()
{
    char myDate[12];
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(myDate, "%02d/%02d/%d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
    strcpy(p.date, myDate);

    fp = fopen("pets.txt", "ab");
    if (fp == NULL)
    {
        printf("Error opening file for writing.\n");
        return;
    }

    printf("Enter Pet ID: ");
    if (scanf("%d", &p.id) != 1)
    {
        printf("Invalid input ID.\n");
        fclose(fp);
        clearInputBuffer();
        return;
    }

    clearInputBuffer();

    printf("Enter Pet Name: ");
    fgets(p.petName, sizeof(p.petName), stdin);
    p.petName[strcspn(p.petName, "\n")] = 0;

    printf("Enter Pet Breed: ");
    fgets(p.petBreed, sizeof(p.petBreed), stdin);
    p.petBreed[strcspn(p.petBreed, "\n")] = 0;

    fwrite(&p, sizeof(p), 1, fp);
    fclose(fp);

    printf("Pet Added Successfully\n");
}

void petList()
{
    system("cls");
    printf("<== Available Pets ==>\n\n");
    printf("%-10s %-30s %-20s %s\n\n", "Pet ID", "Pet Name", "Pet Breed", "Date");

    fp = fopen("pets.txt", "rb");
    if (fp == NULL)
    {
        printf("No pets available.\n");
        return;
    }

    while (fread(&p, sizeof(p), 1, fp) == 1)
    {
        printf("%-10d %-30s %-20s %s\n", p.id, p.petName, p.petBreed, p.date);
    }

    fclose(fp);
}

void del()
{
    int id, f = 0;
    system("cls");
    printf("<== Remove Pets ==>\n\n");
    printf("Enter Pet ID to remove: ");
    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID input.\n");
        clearInputBuffer();
        return;
    }

    FILE *ft;

    fp = fopen("pets.txt", "rb");
    if (fp == NULL)
    {
        printf("No pet file found.\n");
        return;
    }

    ft = fopen("temp.txt", "wb");
    if (ft == NULL)
    {
        printf("Error creating temporary file.\n");
        fclose(fp);
        return;
    }

    while (fread(&p, sizeof(p), 1, fp) == 1)
    {
        if (id == p.id)
        {
            f = 1;
        }
        else
        {
            fwrite(&p, sizeof(p), 1, ft);
        }
    }

    fclose(fp);
    fclose(ft);

    remove("pets.txt");
    rename("temp.txt", "pets.txt");

    if (f == 1)
        printf("\nDeleted Successfully.\n");
    else
        printf("\nRecord Not Found!\n");
}

void issuePet()
{
    char myDate[12];
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(myDate, "%02d/%02d/%d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
    strcpy(c.date, myDate);

    int f = 0;

    system("cls");
    printf("<== Sell Pet ==>\n\n");

    printf("Enter Pet ID to sell: ");
    if (scanf("%d", &c.id) != 1)
    {
        printf("Invalid ID input.\n");
        clearInputBuffer();
        return;
    }

    clearInputBuffer();

    fp = fopen("pets.txt", "rb");
    if (fp == NULL)
    {
        printf("Pet list file not found.\n");
        return;
    }

    while (fread(&p, sizeof(p), 1, fp) == 1)
    {
        if (p.id == c.id)
        {
            strcpy(c.petName, p.petName);
            f = 1;
            break;
        }
    }
    fclose(fp);

    if (f == 0)
    {
        printf("No pet found with this ID.\n");
        return;
    }

    fp = fopen("issue.txt", "ab");
    if (fp == NULL)
    {
        printf("Error opening sold file.\n");
        return;
    }

    printf("Enter Customer Name: ");
    fgets(c.cName, sizeof(c.cName), stdin);
    c.cName[strcspn(c.cName, "\n")] = 0;

    printf("Enter Customer Contact: ");
    fgets(c.cContact, sizeof(c.cContact), stdin);
    c.cContact[strcspn(c.cContact, "\n")] = 0;

    fwrite(&c, sizeof(c), 1, fp);
    fclose(fp);

    printf("Pet Sold Successfully\n");
}

void issueList()
{
    system("cls");
    printf("<== Sold Pets List ==>\n\n");
    printf("%-10s %-30s %-20s %-30s %s\n\n", "ID", "Customer Name", "Contact", "Pet Name", "Date");

    fp = fopen("issue.txt", "rb");
    if (fp == NULL)
    {
        printf("No sold pets found.\n");
        return;
    }

    while (fread(&c, sizeof(c), 1, fp) == 1)
    {
        printf("%-10d %-30s %-20s %-30s %s\n", c.id, c.cName, c.cContact, c.petName, c.date);
    }

    fclose(fp);
}
