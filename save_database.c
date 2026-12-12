#include "inverted_search.h"
int save_database( Wlist *head[])
{
    char file_name[FNAME_SIZE];
    printf("Enter file name where you want svae: ");
    scanf("%s",file_name);
    FILE *fptr=fopen(file_name,"w");
    if(fptr==NULL)
    {
        printf("Error : unable the file you entered\n");
        return FAILURE;
    }
    fprintf(fptr,"+---------+--------------+--------------+--------------------+--------------+\n");
    fprintf(fptr,"| %-7s | %-12s | %-12s | %-18s | %-12s |\n","Index", "Words", "File Count", "File Name", "Word Count");
    fprintf(fptr,"+---------+--------------+--------------+--------------------+--------------+\n");
    for(int i=0;i<27;i++)
    {
        if (head[i]!=NULL)
        {
            /* code */
            write_databasefile(head[i],fptr);
        }
        
    }
    fclose(fptr);
}
void write_databasefile(Wlist *head,FILE* databasefile)
{
    while(head!=NULL)
    {
        fprintf(databasefile, "| %-7d | %-12s | %-12d ", tolower(head->word[0])%97, head->word, head->file_count);
        Ltable *temp=head->Tlink;
        int first=1;
            while(temp!=NULL)
            {
                if(first)
                {
                    first=0;
                }
                else
                {
                    fprintf(databasefile, "| %-7s | %-12s | %-12s ","", "", "");
                }
                fprintf(databasefile, "| %-18s | %-12d |\n", temp->file_name, temp->word_count);
                temp=temp->table_link;
            }
        fprintf(databasefile,"+---------+--------------+--------------+--------------------+--------------+\n");
        head=head->link;
    }
}
