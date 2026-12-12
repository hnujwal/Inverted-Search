#include "inverted_search.h"
void display_database( Wlist *head[])
{
        
printf("+---------+--------------+--------------+--------------------+--------------+\n");
printf(BOLD CYAN"| %-7s | %-12s | %-12s | %-18s | %-12s |\n"RESET,"Index", "Words", "File Count", "File Name", "Word Count");
printf("+---------+--------------+--------------+--------------------+--------------+\n");    
for (int i = 0; i < 27; i++)
    {
        if(head[i]!=NULL)
        {
            print_word_count(head[i]);
        }
    }

    
}
int print_word_count(Wlist *head)
{
    while (head!=NULL)
    {
        /* code */
        printf("| %-7d | %-12s | %-12d ",tolower(head->word[0])%97,head->word,head->file_count);
        Ltable *Thead=head->Tlink;
        int first=1;
        while (Thead!=NULL)
        {
            /* code */
            if(first)
            {
                first=0;
            }else
            {
                printf("| %-7s | %-12s | %-12s ","", "", "");
            }
            printf("| %-18s | %-12d |\n",Thead->file_name,Thead->word_count);
            Thead=Thead->table_link;
        }
    printf("+---------+--------------+--------------+--------------------+--------------+\n");
        head=head->link;  
    }
    
}