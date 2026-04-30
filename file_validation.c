#include "inverted_Search.h"

void file_validation_n_file_list(Flist **f_head, char *argv[])
{
    int i = 1, empty;
    while (argv[i] != NULL)
    {
        empty = isFileEmpty(argv[i]);
        if (empty == FILE_NOTAVAILABLE)
        {
            printf("File: %s is not avaialable\n", argv[i]);
            printf("Hence we are not adding that file into file linked list\n");
            i++;
            continue;
        }
        else if (empty == FILE_EMPTY)
        {
            printf("File: %s is not having any content\n", argv[i]);
            printf("Hence we are not adding that file into file linked list\n");
            i++;
            continue;
        }
        else
        {
            //add the file to the LL
            int ret_val = to_create_list_of_files(f_head, argv[i]);
            if(ret_val == SUCCESS)
            {
                printf("Successfully inserted %s file into file linked list\n", argv[i]);
            }
            else if(ret_val == REPEATATION)
            {
                printf("File %s is already present in the list\n", argv[i]);
            }
            else
            {
                printf("Unable to add file %s\n", argv[i]);
            }
        }

        i++;
    }
}

int isFileEmpty(char *filename)
{
    FILE *fptr = fopen(filename, "r");

    // File not available
    if (fptr == NULL)
    {
        return FILE_NOTAVAILABLE;
    }

    // Move to end
    fseek(fptr, 0, SEEK_END);

    // Check if empty
    if (ftell(fptr) == 0)
    {
        fclose(fptr);
        return FILE_EMPTY;
    }

    fclose(fptr);
    return SUCCESS;
}

int to_create_list_of_files(Flist **f_head, char *filename)
{
    //Linked list of all the input files
    //1. TO DO
    //check for duplecate
    //insert_last -- instead of int it is string
    //if addedd return the success macro else failure
    Flist *temp = *f_head;

    while (temp)
    {
        if (strcmp(temp->file_name, filename) == 0)
        {
            return REPEATATION;
        }
        temp = temp->link;
    }

    Flist *new = malloc(sizeof(Flist));
    strcpy(new->file_name, filename);
    new->link = NULL;

    if (*f_head == NULL)
    {
        *f_head = new;
    }
    else
    {
        temp = *f_head;
        while (temp->link)
        {
            temp = temp->link;
        }
        temp->link = new;
    }

    return SUCCESS;

}