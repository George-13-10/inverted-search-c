#include "inverted_Search.h"

int save_database(Wlist *head[])
{
    char file_name[FNAME_SIZE];
    printf("Enter the filename: ");
    scanf("%s", file_name);

    // open the file in write mode
    FILE *fptr = fopen(file_name, "w");

    // check whether file opened successfully or not
    if (fptr == NULL)
    {
        printf("Error opening file\n");
        return FAILURE;
    }

    // traverse through all hash index positions
    int i;
    for(i = 0; i < 27; i++)
    {
        // if index contains data, write it into file
        if(head[i] != NULL)
        {
            write_databasefile(head[i], fptr);
        }
    }

    // close the file after writing
    fclose(fptr);

    // indicate successful save operation
    return SUCCESS;
}


void write_databasefile(Wlist *head, FILE *datafile)
{
    // traverse through each word node
    while (head)
    {
        // write index, word and number of files
        fprintf(datafile, "#%d;%s;%d;",
                tolower(head->word[0]) - 'a',
                head->word,
                head->file_count);

        // access the linked list of files for that word
        Ltable *temp = head->Tlink;

        // traverse each file node
        while (temp)
        {
            // write filename and word count in that file
            fprintf(datafile, "%s;%d;",
                    temp->file_name,
                    temp->word_count);

            // move to next file node
            temp = temp->table_link;
        }

        // move to next line after one word entry
        fprintf(datafile, "\n");

        // move to next word node
        head = head->link;
    }
}