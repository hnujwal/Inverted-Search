#include "inverted_search.h"

int main(int argc, char *argv[])
{

    // validation CLA
    if (argc <= 1)
    {
        printf("Enter the valid number of arguments\n");
        printf("E.g., ./inverted.exe file1.txt file2.txt.......\n");
        return 0;
    }
    int choice;
    char ch;
    //create the file linked list
    //declare a head pointer
    Flist *f_head = NULL;
    //create the word linked list
    Wlist *head[27] = {NULL};
    //vlidation of CLA(availability, content, repeatation)
    file_validation_n_file_list(&f_head, argv);
    if(f_head == NULL) //if LL is empty -- no file is added
    {
        printf("ERROR: No files added to file linked list\n");
        printf("INFO: Hence the process will be terminated\n");
        return 1;
    }
    //prompt the menu for user
    do
    {
    printf("----------------------------------------------------\n");
    printf("                      Menu                           \n");
    printf("----------------------------------------------------\n");
    printf("    1. Create Database\n");
    printf("    2. Display Database\n");
    printf("    3. Search Database\n");
    printf("    4. Update Database\n");
    printf("    5. Save Database\n");
    printf("    6. Exit\n");
    printf("Enter your choice\n");
    scanf(" %d", &choice);
    switch (choice)
    {
        case 1:
            create_database(f_head, head);
            printf("INFO: Database created successfully\n");
            printf("Do you want to continue?(y/n): ");
            scanf(" %c", &ch);
            break;
        case 2:
            display_database(head);
            printf("Do you want to continue?(y/n): ");
            scanf(" %c", &ch);
            break;
        case 3:
        {
            char word[WORD_SIZE];
            printf("Enter the word you want to search : ");
            scanf(" %s",word);
            int index=tolower(word[0])%97;
            if(!(index >= 0 && index <= 25))
            {
                index = 26;
            }
            if(head[index]==NULL)
            {
                printf("INFO: The word %s is not found in database\n", word);
            }
            else
            {
            search(head[index], word);
            }
            printf("Do you want to continue?(y/n): ");
            scanf(" %c", &ch);
            break;
        }
        case 4:
        {
            update_database(head,&f_head);
            printf("Do you want to continue?(y/n): ");
            scanf(" %c", &ch); 
            break;
        }
        case 5:
        {
            save_database(head);
            printf("Do you want to continue?(y/n): ");
            scanf(" %c", &ch);
            break;
        }

    }
    } while (choice != 6 && (ch == 'y' || ch == 'Y'));
}
