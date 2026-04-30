#include "inverted_Search.h"

extern char *fname;

int insert_at_last(Wlist **head, data_t *data)
{
    // create Wlist node
    Wlist *new = malloc(sizeof(Wlist));
    if(new == NULL)
    {
        return FAILURE;
    }

    // update word node
    strcpy(new->word, data);
    new->file_count = 1;
    new->link = NULL;

    // create first Ltable node
    Ltable *lt = malloc(sizeof(Ltable));
    if(lt == NULL)
    {
        free(new);
        return FAILURE;
    }

    lt->word_count = 1;
    strcpy(lt->file_name, fname);
    lt->table_link = NULL;

    // link Ltable to Wlist
    new->Tlink = lt;

    // insert into Wlist
    if(*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    Wlist *temp = *head;

    while(temp->link != NULL)
    {
        temp = temp->link;
    }

    temp->link = new;

    return SUCCESS;
}