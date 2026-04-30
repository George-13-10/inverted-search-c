#include "inverted_Search.h"
char *fname;
void create_database(Flist *f_head, Wlist *head[])
{
    while(f_head)
    {
        //read each file one after the other
        read_datafile(f_head, head, f_head->file_name);
        //move the file head to node
        f_head = f_head->link;
    }
}
//function to read the content of the file and create Wlist
Wlist *read_datafile(Flist *file, Wlist *head[], char *filename)
{
    //open the file in read mode
    FILE *fptr = fopen(filename, "r");

    if(fptr == NULL)
    {
        printf("Error opening file %s\n", filename);
        return NULL;
    }

    fname = filename;  

    //validate the file is open or not
    char word[WORD_SIZE];
    while(fscanf(fptr,"%s", word) != EOF)
    {
        int flag = 1;

        //find the index of the word
        int index = tolower(word[0])-'a' ;
        if(!(index >= 0 && index <= 25))
        {
            index = 26;
        }
        if(head[index] != NULL)
        {
            //traverse in the list to find the repeated word
            Wlist *temp = head[index];
            //compare the new word with each node word
            while(temp)
            {
                if(!strcmp(temp->word, word))//word is same
                {
                    //update the word count or file
                    update_word_count(&temp, filename);//curret word ad filename
                    flag = 0;
                    break;
                }
                temp = temp->link; 
            }
        }
        if(flag == 1)
            insert_at_last(&head[index], word);//if word is not repeated or head is empty
    }
    fclose(fptr);
    return NULL;
}
int update_word_count(Wlist **head, char *filename)
{
    //3. To Do
    //check filename are same or not
    //if filename is same -- increment the word count
    //if filename are different -- increment file_count
    //create a new Ltable node

    // check if Tlink is NULL (first time case)
    if((*head)->Tlink == NULL)
    {
        Ltable *new = malloc(sizeof(Ltable));
        if(new == NULL)
        {
            return FAILURE;
        }

        strcpy(new->file_name, filename);
        new->word_count = 1;
        new->table_link = NULL;

        (*head)->Tlink = new;
        (*head)->file_count = 1;

        return SUCCESS;
    }

    Ltable *temp = (*head)->Tlink;   

    while (temp)
    {
        if (strcmp(temp->file_name, filename) == 0)
        {
            temp->word_count++;
            return SUCCESS;
        }

        temp = temp->table_link;
    }

    Ltable *new = malloc(sizeof(Ltable));
    if(new == NULL)
    {
        return FAILURE;
    }

    strcpy(new->file_name, filename);
    new->word_count = 1;
    new->table_link = (*head)->Tlink;

    (*head)->Tlink = new;
    (*head)->file_count++;

    return SUCCESS;
}