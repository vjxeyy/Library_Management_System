
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void display_books();
void issue_book();
void return_book();
void add_book();
void delete_book();
void search_book();
int book_id_exists(int id);

struct bookrec
{
    int bid;
    char bname[100];
    char bauthor[100];
    char bstatus;
} book;

FILE *librec;

int main()
{
    int choice = 0;

    printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");

    do
    {
        
        printf("\nMENU:\n");
        printf("1. Add a Book\n");
        printf("2. Delete a Book\n");
        printf("3. Display Books\n");
        printf("4. Search a Book\n");
        printf("5. Issue a Book\n");
        printf("6. Return a Book\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
            case 1:
                add_book();
                break;

            case 2:
                delete_book();
                break;

            case 3:
                display_books();
                break;

            case 4:
                search_book();
                break;

            case 5:
                issue_book();
                break;

            case 6:
                return_book();
                break;

            case 7:
                printf("Exiting Library Management System...\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 7);

    return 0;
}

void add_book()
{
    printf("\nEnter Book ID: ");

    if (scanf("%d", &book.bid) != 1)
    {
        printf("Invalid Book ID!\n");
        while (getchar() != '\n');
        return;
    }

    if (book_id_exists(book.bid))
    {
        printf("Book ID already exists!\n");
        return;
    }

    printf("Enter Book Name: ");
    scanf(" %99[^\n]", book.bname);

    printf("Enter Author Name: ");
    scanf(" %99[^\n]", book.bauthor);

    book.bstatus = 'A';

    librec = fopen("library.txt", "a");

    if (librec == NULL)
    {
        printf("Unable to open file!\n");
        return;
    }

    fprintf(librec, "%d\t%s\t%s\t%c\n",
            book.bid, book.bname, book.bauthor, book.bstatus);

    fclose(librec);

    printf("Book added successfully!\n");
}

void display_books()
{
    char line[300];

    librec = fopen("library.txt", "r");

    if (librec == NULL)
    {
        printf("No books found!\n");
        return;
    }

    printf("\n%-10s %-30s %-25s %-10s\n",
           "Book ID", "Book Name", "Author", "Status");

    printf("\n");

    while (fgets(line, sizeof(line), librec) != NULL)
    {
        if (sscanf(line, "%d\t%99[^\t]\t%99[^\t]\t %c",
                   &book.bid, book.bname, book.bauthor,
                   &book.bstatus) == 4)
        {
            printf("%-10d %-30s %-25s %-10s\n",
                   book.bid, book.bname, book.bauthor,
                   book.bstatus == 'A' ? "Available" : "Issued");
        }
    }

    fclose(librec);
}

void search_book()
{
    int id, found = 0;
    char line[300];

    printf("\nEnter Book ID to search: ");

    if (scanf("%d", &id) != 1)
    {
        printf("Invalid Book ID!\n");
        while (getchar() != '\n');
        return;
    }

    librec = fopen("library.txt", "r");

    if (librec == NULL)
    {
        printf("No books found!\n");
        return;
    }

    while (fgets(line, sizeof(line), librec) != NULL)
    {
        if (sscanf(line, "%d\t%99[^\t]\t%99[^\t]\t %c",
                   &book.bid, book.bname, book.bauthor,
                   &book.bstatus) == 4)
        {
            if (book.bid == id)
            {
                printf("\nBook Found!\n");
                printf("Book ID   : %d\n", book.bid);
                printf("Book Name : %s\n", book.bname);
                printf("Author    : %s\n", book.bauthor);
                printf("Status    : %s\n",
                       book.bstatus == 'A' ? "Available" : "Issued");

                found = 1;
                break;
            }
        }
    }

    fclose(librec);

    if (!found)
        printf("Book not found!\n");
}

int book_id_exists(int id)
{
    char line[300];
    int temp_id;

    librec = fopen("library.txt", "r");

    if (librec == NULL)
        return 0;

    while (fgets(line, sizeof(line), librec) != NULL)
    {
        if (sscanf(line, "%d", &temp_id) == 1)
        {
            if (temp_id == id)
            {
                fclose(librec);
                return 1;
            }
        }
    }

    fclose(librec);
    return 0;
}

void issue_book()
{
    int id, found = 0;
    char line[300];

    printf("\nEnter Book ID to issue: ");

    if (scanf("%d", &id) != 1)
    {
        printf("Invalid Book ID!\n");
        while (getchar() != '\n');
        return;
    }

    librec = fopen("library.txt", "r");

    if (librec == NULL)
    {
        printf("No books found!\n");
        return;
    }

    FILE *temp = fopen("temp.txt", "w");

    if (temp == NULL)
    {
        fclose(librec);
        printf("Unable to create temporary file!\n");
        return;
    }

    while (fgets(line, sizeof(line), librec) != NULL)
    {
        if (sscanf(line, "%d\t%99[^\t]\t%99[^\t]\t %c",
                   &book.bid, book.bname, book.bauthor,
                   &book.bstatus) == 4)
        {
            if (book.bid == id)
            {
                found = 1;

                if (book.bstatus == 'A')
                {
                    book.bstatus = 'I';
                    printf("Book issued successfully!\n");
                }
                else
                {
                    printf("Book is already issued!\n");
                }

                fprintf(temp, "%d\t%s\t%s\t%c\n",
                        book.bid, book.bname, book.bauthor,
                        book.bstatus);
            }
            else
            {
                fputs(line, temp);
            }
        }
        else
        {
            fputs(line, temp);
        }
    }

    fclose(librec);
    fclose(temp);

    if (remove("library.txt") == 0)
        rename("temp.txt", "library.txt");
    else
    {
        remove("temp.txt");
        printf("Unable to update library file!\n");
        return;
    }

    if (!found)
        printf("Book not found!\n");
}

void return_book()
{
    int id, found = 0;
    char line[300];

    printf("\nEnter Book ID to return: ");

    if (scanf("%d", &id) != 1)
    {
        printf("Invalid Book ID!\n");
        while (getchar() != '\n');
        return;
    }

    librec = fopen("library.txt", "r");

    if (librec == NULL)
    {
        printf("No books found!\n");
        return;
    }

    FILE *temp = fopen("temp.txt", "w");

    if (temp == NULL)
    {
        fclose(librec);
        printf("Unable to create temporary file!\n");
        return;
    }

    while (fgets(line, sizeof(line), librec) != NULL)
    {
        if (sscanf(line, "%d\t%99[^\t]\t%99[^\t]\t %c",
                   &book.bid, book.bname, book.bauthor,
                   &book.bstatus) == 4)
        {
            if (book.bid == id)
            {
                found = 1;

                if (book.bstatus == 'I')
                {
                    book.bstatus = 'A';
                    printf("Book returned successfully!\n");
                }
                else
                {
                    printf("Book is already available!\n");
                }

                fprintf(temp, "%d\t%s\t%s\t%c\n",
                        book.bid, book.bname, book.bauthor,
                        book.bstatus);
            }
            else
            {
                fputs(line, temp);
            }
        }
        else
        {
            fputs(line, temp);
        }
    }

    fclose(librec);
    fclose(temp);

    if (remove("library.txt") == 0)
        rename("temp.txt", "library.txt");
    else
    {
        remove("temp.txt");
        printf("Unable to update library file!\n");
        return;
    }

    if (!found)
        printf("Book not found!\n");
}

void delete_book()
{
    int id, found = 0, can_delete = 0;
    char line[300];

    printf("\nEnter Book ID to delete: ");

    if (scanf("%d", &id) != 1)
    {
        printf("Invalid Book ID!\n");
        while (getchar() != '\n');
        return;
    }

    librec = fopen("library.txt", "r");

    if (librec == NULL)
    {
        printf("No books found!\n");
        return;
    }

    FILE *temp = fopen("temp.txt", "w");

    if (temp == NULL)
    {
        fclose(librec);
        printf("Unable to create temporary file!\n");
        return;
    }

    while (fgets(line, sizeof(line), librec) != NULL)
    {
        if (sscanf(line, "%d\t%99[^\t]\t%99[^\t]\t %c",
                   &book.bid, book.bname, book.bauthor,
                   &book.bstatus) == 4)
        {
            if (book.bid == id)
            {
                found = 1;

                if (book.bstatus == 'A')
                {
                    can_delete = 1;
                }
                else
                {
                    printf("Cannot delete an issued book!\n");
                    fputs(line, temp);
                }
            }
            else
            {
                fputs(line, temp);
            }
        }
        else
        {
            fputs(line, temp);
        }
    }

    fclose(librec);
    fclose(temp);

    if(found == 1)
    {
        remove("library.bak");

        if(rename("library.txt", "library.bak") != 0)
        {
            remove("temp.txt");
            printf("\nUnable to replace library file!");
            return;
        }

        if(rename("temp.txt", "library.txt") != 0)
        {
            rename("library.bak", "library.txt");
            remove("temp.txt");

            printf("\nUnable to update library file!");
            return;
        }

        remove("library.bak");

        printf("\nBook deleted successfully!");
    }
    else
    {
        remove("temp.txt");
        printf("\nBook ID not found!");
    }    
}