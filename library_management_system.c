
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

/* Main function */
int main()
{
    int choice = 0;
    int ch;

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
            if (feof(stdin))
                break;

            printf("Invalid input!\n");

            while ((ch = getchar()) != '\n' && ch != EOF);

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

/* Add a new book */
void add_book()
{
    printf("\nEnter Book ID: ");

    if (scanf("%d", &book.bid) != 1)
    {
        printf("Invalid Book ID!\n");
        while (getchar() != '\n' && !feof(stdin));
        return;
    }

    if (book.bid <= 0)
    {
        printf("Book ID must be positive!\n");
        return;
    }

    if (book_id_exists(book.bid))
    {
        printf("Book ID already exists!\n");
        return;
    }

    printf("Enter Book Name: ");

    if (scanf(" %99[^\t\n]", book.bname) != 1)
    {
        printf("Invalid Book Name!\n");
        return;
    }

    printf("Enter Author Name: ");

    if (scanf(" %99[^\t\n]", book.bauthor) != 1)
    {
        printf("Invalid Author Name!\n");
        return;
    }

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

/* Display all books */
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

    printf("--------------------------------------------------------------------------\n");

    while (fgets(line, sizeof(line), librec) != NULL)
    {
        if (sscanf(line, "%d\t%99[^\t]\t%99[^\t]\t %c",
                   &book.bid, book.bname, book.bauthor,
                   &book.bstatus) == 4)
        {
            if (book.bstatus == 'A' || book.bstatus == 'I')
            {
                printf("%-10d %-30s %-25s %-10s\n",
                       book.bid, book.bname, book.bauthor,
                       book.bstatus == 'A' ? "Available" : "Issued");
            }
        }
    }

    fclose(librec);
}

/* Search for a book */
void search_book()
{
    int id, found = 0;
    char line[300];

    printf("\nEnter Book ID to search: ");

    if (scanf("%d", &id) != 1)
    {
        printf("Invalid Book ID!\n");
        while (getchar() != '\n' && !feof(stdin));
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
            if (book.bid == id &&
                (book.bstatus == 'A' || book.bstatus == 'I'))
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

/* Check whether a Book ID already exists */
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

/* Issue a book */
void issue_book()
{
    char info[300];
    int id, found = 0;
    long line_start, pos;
    char *last_tab;

    librec = fopen("library.txt", "r+b");

    if (librec == NULL)
    {
        printf("Library file not found!\n");
        return;
    }

    printf("\nEnter Book ID to issue: ");

    if (scanf("%d", &id) != 1)
    {
        printf("Invalid Book ID!\n");
        while (getchar() != '\n' && !feof(stdin));
        fclose(librec);
        return;
    }

    while (1)
    {
        line_start = ftell(librec);

        if (fgets(info, sizeof(info), librec) == NULL)
            break;

        if (sscanf(info, "%d\t%99[^\t]\t%99[^\t]\t %c",
                   &book.bid, book.bname,
                   book.bauthor, &book.bstatus) != 4)
            continue;

        if (book.bid == id)
        {
            found = 1;

            if (book.bstatus == 'I')
            {
                printf("Book is already issued!\n");
            }
            else if (book.bstatus == 'A')
            {
                last_tab = strrchr(info, '\t');

                if (last_tab == NULL)
                {
                    printf("Invalid book record!\n");
                    break;
                }

                pos = line_start + (long)(last_tab - info) + 1;

                if (fseek(librec, pos, SEEK_SET) != 0 ||
                    fputc('I', librec) == EOF)
                {
                    printf("Unable to update book status!\n");
                }
                else
                {
                    printf("Book issued successfully!\n");
                }
            }
            else
            {
                printf("Invalid book status!\n");
            }

            break;
        }
    }

    if (!found)
        printf("Book ID not found!\n");

    fclose(librec);
}

/* Return a book */
void return_book()
{
    char info[300];
    int id, found = 0;
    long line_start, pos;
    char *last_tab;

    librec = fopen("library.txt", "r+b");

    if (librec == NULL)
    {
        printf("Library file not found!\n");
        return;
    }

    printf("\nEnter Book ID to return: ");

    if (scanf("%d", &id) != 1)
    {
        printf("Invalid Book ID!\n");
        while (getchar() != '\n' && !feof(stdin));
        fclose(librec);
        return;
    }

    while (1)
    {
        line_start = ftell(librec);

        if (fgets(info, sizeof(info), librec) == NULL)
            break;

        if (sscanf(info, "%d\t%99[^\t]\t%99[^\t]\t %c",
                   &book.bid, book.bname,
                   book.bauthor, &book.bstatus) != 4)
            continue;

        if (book.bid == id)
        {
            found = 1;

            if (book.bstatus == 'A')
            {
                printf("Book is already available!\n");
            }
            else if (book.bstatus == 'I')
            {
                last_tab = strrchr(info, '\t');

                if (last_tab == NULL)
                {
                    printf("Invalid book record!\n");
                    break;
                }

                pos = line_start + (long)(last_tab - info) + 1;

                if (fseek(librec, pos, SEEK_SET) != 0 ||
                    fputc('A', librec) == EOF)
                {
                    printf("Unable to update book status!\n");
                }
                else
                {
                    printf("Book returned successfully!\n");
                }
            }
            else
            {
                printf("Invalid book status!\n");
            }

            break;
        }
    }

    if (!found)
        printf("Book ID not found!\n");

    fclose(librec);
}

/* Delete a book */
void delete_book()
{
    char info[300];
    int id, found = 0, can_delete = 0;

    FILE *temp;

    librec = fopen("library.txt", "r");

    if (librec == NULL)
    {
        printf("Library file not found!\n");
        return;
    }

    temp = fopen("temp.txt", "w");

    if (temp == NULL)
    {
        printf("Unable to create temporary file!\n");
        fclose(librec);
        return;
    }

    printf("\nEnter Book ID to delete: ");

    if (scanf("%d", &id) != 1)
    {
        printf("Invalid Book ID!\n");
        while (getchar() != '\n' && !feof(stdin));
        fclose(librec);
        fclose(temp);
        remove("temp.txt");
        return;
    }

    while (fgets(info, sizeof(info), librec) != NULL)
    {
        if (sscanf(info, "%d\t%99[^\t]\t%99[^\t]\t %c",
                   &book.bid, book.bname,
                   book.bauthor, &book.bstatus) == 4)
        {
            if (book.bid == id)
            {
                found = 1;

                if (book.bstatus == 'A')
                {
                    can_delete = 1;
                }
                else if (book.bstatus == 'I')
                {
                    printf("Cannot delete an issued book!\n");
                    fputs(info, temp);
                }
                else
                {
                    printf("Invalid book status. Cannot delete!\n");
                    fputs(info, temp);
                }
            }
            else
            {
                fputs(info, temp);
            }
        }
        else
        {
            fputs(info, temp);
        }
    }

    fclose(librec);
    fclose(temp);

    if (!found)
    {
        remove("temp.txt");
        printf("Book ID not found!\n");
        return;
    }

    if (!can_delete)
    {
        remove("temp.txt");
        return;
    }

    remove("library.bak");

    if (rename("library.txt", "library.bak") != 0)
    {
        remove("temp.txt");
        printf("Unable to replace library file!\n");
        return;
    }

    if (rename("temp.txt", "library.txt") != 0)
    {
        if (rename("library.bak", "library.txt") != 0)
        {
            printf("Unable to restore original file! Backup remains as library.bak\n");
            remove("temp.txt");
            return;
        }

        remove("temp.txt");
        printf("Unable to update library file!\n");
        return;
    }

    remove("library.bak");

    printf("Book deleted successfully!\n");
}
