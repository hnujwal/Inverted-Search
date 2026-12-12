#include "inverted_search.h"
int update_database( Wlist *head[], Flist **f_head)
{
 int empty;
 char file_name[FNAME_SIZE];
 printf("Enter the File name to be updated:\n");
 scanf("%s",file_name);
 empty = isFileEmpty(file_name);
 if(empty == FILE_EMPTY) {
     printf("ERROR: File %s is Empty\n", file_name);
     return 0;
 }
 else if (empty==FILE_NOTAVAILABLE)
 {
    /* code */
    printf("ERROR: File %s is not available\n",file_name);
 }
 else
 {
 
        int status=to_create_list_of_files(f_head,file_name);
        if(status==SUCCESS)
        {  
            printf("INFO: Successfully inserted %s file into file linked list\n",file_name);
            while(*f_head)
            {
                if(strcmp((*f_head)->file_name,file_name)==0)
                {
                    break;
                }
                *f_head=(*f_head)->link;
            }
            create_database(*f_head,head);
        }
        else if(status==REPEATATION)
        {
            printf("INFO: File %s is already present in the database\n", file_name);
            return 0;
        }
    }
}