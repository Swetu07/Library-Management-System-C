#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "library.h"

void addBook()
{
    struct Book b;

    FILE *fp = fopen("books.dat", "ab");

    if(fp == NULL)
    {
        printf("\nError Opening File!\n");
        return;
    }

    printf("\n========== ADD BOOK ==========\n");

    printf("Enter Book ID : ");
    scanf("%d", &b.bookId);

    printf("Enter Book Title : ");
    scanf(" %[^\n]", b.title);

    printf("Enter Author Name : ");
    scanf(" %[^\n]", b.author);

    printf("Enter Quantity : ");
    scanf("%d", &b.quantity);

    fwrite(&b, sizeof(struct Book), 1, fp);

    fclose(fp);

    printf("\nBook Added Successfully!\n");
}
void displayBooks()
{
    struct Book b;

    FILE *fp = fopen("books.dat", "rb");

    if(fp == NULL)
    {
        printf("\nNo Books Found!\n");
        return;
    }

    printf("\n===============================================================\n");
    printf("Book ID\tTitle\t\t\tAuthor\t\t\tQuantity\n");
    printf("===============================================================\n");

    while(fread(&b,sizeof(struct Book),1,fp))
    {
        printf("%d\t%-20s\t%-20s\t%d\n",
               b.bookId,
               b.title,
               b.author,
               b.quantity);
    }

    printf("===============================================================\n");

    fclose(fp);
}
void searchBook()
{
    int id;
    struct Book b;

    FILE *fp = fopen("books.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Books Found!\n");
        return;
    }

    printf("\nEnter Book ID : ");
    scanf("%d",&id);

    while(fread(&b,sizeof(struct Book),1,fp))
    {
        if(b.bookId==id)
        {
            printf("\nBook Found!\n");
            printf("Book ID : %d\n",b.bookId);
            printf("Title   : %s\n",b.title);
            printf("Author  : %s\n",b.author);
            printf("Quantity: %d\n",b.quantity);

            fclose(fp);
            return;
        }
    }

    printf("\nBook Not Found!\n");

    fclose(fp);
}
void issueBook()
{
    int id;
    struct Book b;

    FILE *fp = fopen("books.dat","rb+");

    if(fp==NULL)
    {
        printf("\nNo Books Found!\n");
        return;
    }

    printf("\nEnter Book ID : ");
    scanf("%d",&id);

    while(fread(&b,sizeof(struct Book),1,fp))
    {
        if(b.bookId==id)
        {
            if(b.quantity>0)
            {
                b.quantity--;

                fseek(fp,-(long)sizeof(struct Book),SEEK_CUR);

                fwrite(&b,sizeof(struct Book),1,fp);

                printf("\nBook Issued Successfully!\n");
            }
            else
            {
                printf("\nBook Out Of Stock!\n");
            }

            fclose(fp);
            return;
        }
    }

    printf("\nBook Not Found!\n");

    fclose(fp);
}
void returnBook()
{
    int id;
    struct Book b;

    FILE *fp=fopen("books.dat","rb+");

    if(fp==NULL)
    {
        printf("\nNo Books Found!\n");
        return;
    }

    printf("\nEnter Book ID : ");
    scanf("%d",&id);

    while(fread(&b,sizeof(struct Book),1,fp))
    {
        if(b.bookId==id)
        {
            b.quantity++;

            fseek(fp,-(long)sizeof(struct Book),SEEK_CUR);

            fwrite(&b,sizeof(struct Book),1,fp);

            printf("\nBook Returned Successfully!\n");

            fclose(fp);
            return;
        }
    }

    printf("\nBook Not Found!\n");

    fclose(fp);
}
void deleteBook()
{
    int id,found=0;

    struct Book b;

    FILE *fp=fopen("books.dat","rb");
    FILE *temp=fopen("temp.dat","wb");

    if(fp==NULL)
    {
        printf("\nNo Books Found!\n");
        return;
    }

    printf("\nEnter Book ID : ");
    scanf("%d",&id);

    while(fread(&b,sizeof(struct Book),1,fp))
    {
        if(b.bookId==id)
        {
            found=1;
            continue;
        }

        fwrite(&b,sizeof(struct Book),1,temp);
    }

    fclose(fp);
    fclose(temp);

    remove("books.dat");
    rename("temp.dat","books.dat");

    if(found)
        printf("\nBook Deleted Successfully!\n");
    else
        printf("\nBook Not Found!\n");
}