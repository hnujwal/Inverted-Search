#include "inverted_search.h"
extern char *file_name;
int insert_at_last(Wlist **head, data_t *data)
{
    Wlist *new=malloc(sizeof(Wlist));
    if(new==NULL)
        return FAILURE;
    new->file_count=1;
    strcpy(new->word,data);
    new->link=NULL;
    new->Tlink=NULL;
    update_link_table(new);
    if(*head==NULL)
    {
        *head=new;
        return SUCCESS;
    }
    Wlist *temp=*head;
    while (temp->link!=NULL)
    {
        temp=temp->link;
    }
    temp->link=new;
    return SUCCESS;
}
int update_link_table(Wlist *head)
{
    Ltable *new=malloc(sizeof(Ltable));
    if(new==NULL)
        return FAILURE;
    new->word_count=1;
    strcpy(new->file_name,file_name);
    new->table_link=NULL;
    if(head->Tlink==NULL)
    {
        head->Tlink=new;
        return SUCCESS;
    }
    Ltable *temp=head->Tlink;
    while (temp->table_link!=NULL)
    {
        temp=temp->table_link;
    }
    temp->table_link=new;
    return SUCCESS;   
}