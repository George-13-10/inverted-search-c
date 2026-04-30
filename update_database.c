#include "inverted_Search.h"

int update_database(Wlist *head[], Flist **f_head)
{
    // prompt user to enter the filename
    char filename[FNAME_SIZE];

    printf("Enter the filename\n");
    scanf("%s", filename);

    // vaidation and the file to LL
    // file_validation_n_file_list
    // 4. TODO - Validation of file and add it to the file LL
    // copy paste from file_validation -- modify the code for single file
    // bring the fhead to the new file node and create database

    // use temp pointer for traversal
    Flist *temp = *f_head;

    while (temp)
    {
        // compare filenames correctly
        if (strcmp(temp->file_name, filename) == 0)
        {
            create_database(temp, head);
            printf("Database updated successfully\n");
            return SUCCESS;
        }

        // move to next node (correct traversal)
        temp = temp->link;
    }


    // check file availability
    int empty = isFileEmpty(filename);

    if (empty == FILE_NOTAVAILABLE)
    {
        printf("File not available\n");
        return FAILURE;
    }
    else if (empty == FILE_EMPTY)
    {
        printf("File is empty\n");
        return FAILURE;
    }

    // add new file to file linked list
    if (to_create_list_of_files(f_head, filename) == SUCCESS)
    {
        // bring the fhead to the new file node
        temp = *f_head;
        while (temp->link)
        {
            temp = temp->link;
        }

        // create database for new file
        create_database(temp, head);

        printf("Database updated successfully\n");
        return SUCCESS;
    }

    // if file not found
    printf("Error updating database\n");
    return FAILURE;
}