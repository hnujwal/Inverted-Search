#include "inverted_search.h"

void file_validation_n_file_list(Flist **f_head, char *argv[])
{
    int i = 1, empty;
    while(argv[i] != NULL)
    {
        empty = isFileEmpty(argv[i]);
        if(empty == FILE_NOTAVAILABLE)
        {
            printf("INFO: File %s is not available\n", argv[i]);
            printf("INFO: Hence we are not adding that file into LL\n");
            i++;
            //continue;
        }
        else if(empty == FILE_EMPTY)
        {
            printf("INFO: File %s is not having any content\n", argv[i]);
            i++;
            //continue;
        }
        else
        {
            int status = to_create_list_of_files(f_head, argv[i]);
            if(status == SUCCESS)
            {
                printf("INFO: Successfully inserted %s file into file linked list\n", argv[i]);
            }
            else if(status == REPEATATION)
            {
                printf("INFO: File %s is already inserted\n", argv[i]);
            }
            else
            {
                printf("INFO: Failed to insert %s file into file linked list\n", argv[i]);
            }
            i++;
        }
    }
}
int to_create_list_of_files(Flist **f_head, char *name)
{
    //1. .....To Do...
    Flist *new = malloc(sizeof(Flist));
    if(new == NULL)
        return FAILURE;
    strcpy(new ->file_name, name);
    new ->link=NULL;
    if(*f_head == NULL)
    {
        *f_head=new;   
        return SUCCESS;
    }
    Flist *temp = *f_head;
    //check for duplecate file and add it to the list
    while(temp->link != NULL)
    {
        if(strcmp(name, temp ->file_name) == 0)
        {
            return REPEATATION;
        }
        temp = temp -> link;
    }
    //SLL -- insert_at_last
    temp -> link = new;
    return SUCCESS;
}
int isFileEmpty(char *filename)
{
    FILE *fptr = fopen(filename, "r");
    //file avaialability
    if(fptr == NULL)
    {
        if(errno == ENOENT)
        {
            return FILE_NOTAVAILABLE;
        }
    }
    //file is empty or not
    fseek(fptr, 0, SEEK_END);
    if(ftell(fptr) == 0)
        return FILE_EMPTY;
    fclose(fptr);
}