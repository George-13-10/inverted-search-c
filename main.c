#include "inverted_Search.h"

int main(int argc , char *argv[])
{
    system("clear"); // clears the screen from previous execution
    
    // Validation of command line arguments
    if(argc <= 1)
    {
        printf("Enter the valid number of arguments\n");
        printf("./Slist.exe file1.txt file2.txt....\n");
        return -1;
    }

    // create file linked list
    // Declare a head pointer
    Flist *f_head = NULL;

    // create hash table for word list
    Wlist *head[27] = {NULL};

    int choice;
    int db_created = 0;   

    // validation of files (availability, content, repetition)
    file_validation_n_file_list(&f_head, argv);

    // if no valid files, terminate program
    if(f_head == NULL)
    {
        printf("No files are added to the file Linked List\n");
        printf("Hence the process is terminated\n");
        return 1;
    }

    /* Prompt user to enter the menu repeatedly */
    while(1)
    {
        printf("\n1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Update Database\n");
        printf("4. Search\n");
        printf("5. Save\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                // create database using file list
                if(db_created == 0)
                {
                    create_database(f_head, head);
                    db_created = 1;
                    printf("Database created successfully\n");
                }
                else
                {
                    printf("Database already created\n");
                }
                break;

            case 2:
                // display entire database
                if(db_created == 0)
                {
                    printf("Create database first\n");
                }
                else
                {
                    display_database(head);
                }
                break;

            case 3:
                // update database with new file
                if(db_created == 0)
                {
                    printf("Create database first\n");
                }
                else
                {
                    update_database(head, &f_head);
                }
                break;

            case 4:
            {
                // search a word in database
                if(db_created == 0)
                {
                    printf("Create database first\n");
                    break;
                }

                char word[WORD_SIZE];
                printf("Enter the word to be searched: ");
                scanf("%s", word);

                // find index using hash function logic
                int index = tolower(word[0]) - 'a';
                if(index < 0 || index > 25)
                    index = 26;

                search(head[index], word);
                break;
            }

            case 5:
                // save database into file
                if(db_created == 0)
                {
                    printf("Create database first\n");
                }
                else
                {
                    save_database(head);
                }
                break;

            case 6:
                // exit from program
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}