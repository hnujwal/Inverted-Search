#include "inverted_search.h"
int search( Wlist *head, char *word)
{
    while (head)
    {
        if (strcmp(head->word,word)==0)
        {
            printf("Info : Word %s found in %d files\n", word, head->file_count);
            Ltable *T=head->Tlink;
            while (T)
            {
                printf("Found in : %s\n", T->file_name);
                T = T->table_link;
            }
            return 0;
        }
        head = head->link;
    }
    printf("Info : Word %s not found\n", word);
}