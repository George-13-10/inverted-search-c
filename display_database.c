#include "inverted_Search.h"

void display_database(Wlist *head[])
{
    //Display the output in a table format
    printf("\n===== INVERTED SEARCH DATABASE =====\n\n");

    printf("Index\tWord\tFiles\tFilename\tCount\n");
    printf("------------------------------------------------------------\n");
    for(int i = 0; i < 27; i++)
    {
        //print alphabetically iterate through the head
        if(head[i] != NULL)
        {
            print_word_count(head[i]);  
        }
    }
    printf("--------------------------------------------------------------\n");

}

//print the details
int print_word_count(Wlist *head)
{
    //traverse through Wlist
    while(head != NULL)
    {
        // calculate index from word
        int index = tolower(head->word[0]) - 'a';
        if(index < 0 || index > 25)
            index = 26;

        printf("%d\t%s\t%d\t\t", index, head->word, head->file_count);

        //I have to get the Tlink table details
        Ltable *Thead = head->Tlink;

        //traverse through the Ltable
        if(Thead != NULL)
        {
            // print first file in same line
            printf("%s\t\t%d\n", Thead->file_name, Thead->word_count);

            Thead = Thead->table_link;

            // print remaining files in next lines
            while(Thead)
            {
                printf("\t\t\t\t%s\t\t%d\n", Thead->file_name, Thead->word_count);
                Thead = Thead->table_link;
            }
        }
        else
        {
            printf("\n");
        }

        head = head->link;
    }

    return SUCCESS;
}