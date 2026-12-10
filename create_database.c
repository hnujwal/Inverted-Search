#include "inverted_search.h"
char *file_name;
void create_database(Flist *f_head, Wlist *head[])
{
    while(f_head)
    {
        //read each file and store into database
        read_datafile(f_head, head,f_head->file_name);
        //move to next file
        f_head = f_head -> link;
    }
}
Wlist * read_datafile(Flist *file, Wlist *head[], char *filename)
{
    int flag=1;
    //open file in read mode
    file_name=filename;
    FILE *fp = fopen(filename, "r");
    char word[WORD_SIZE];
    //Traverse through each word of file
    while(fscanf(fp, "%s", word) != EOF)
    {
        flag=1;
        //calculate index for hash table
        int index = tolower(word[0])%97;
        //check for other characters
        if(!(index >= 0 && index <= 25))
        {
            index = 26;
        }
        //search for word in hash table
        if(head[index]!=NULL)
        {

            Wlist *temp = head[index];
            while(temp)
            {
                if(strcmp(temp->word, word) == 0)
                {
                    //update word count
                    if(update_word_count(&temp, filename)==0)
                    {
                    temp->file_count++;
                    update_link_table(temp);
                    }
                    flag=0;
                    break;
                }
                temp = temp -> link;
            }
        }
        //if word not found then insert at last
        if(flag)
        {
            insert_at_last(&head[index], word);   
        }
    }
    fclose(fp);
}
int update_word_count(Wlist ** head, char * file_name)
{
    Ltable *temp=(*head)->Tlink;
    while (temp!=NULL)
    {
        if(strcmp(temp->file_name,file_name)==0)
        {
            temp->word_count++;
            return 1;
        }
        temp=temp->table_link;
    }
    return 0;         
}
