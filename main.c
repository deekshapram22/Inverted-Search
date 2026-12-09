/*  NAME - DEEKSHA P RAM
    DATE - 11-11-2026
    DESCRIPTION - INVERTED SEARCH
*/


#include "inverted_search.h"

int main(int argc, char *argv[])
{
    if(argc < 2)
    {
        printf("Pass file name.\n");
        return SUCCESS;
    }

    FileNode *head = NULL;
    MainNode *hash_table[HASH_SIZE] = {NULL};
    int db_created = 0;
    int db_updated = 0;
    for(int i = 1; i < argc; i++)
    {
        FILE *fp = fopen(argv[i], "r");
        if(fp == NULL)
        {
            printf("%s file not found\n", argv[i]);
            continue;
        }
        fclose(fp);
        insert_last(&head, argv[i]);
    }
    print_list(head);
    int choice;
    char word[50];
    char filename[50];
    while(1)
    {
        printf("1.Create\n2.Display\n3.Search\n4.Save\n5.Update\n6.Exit\nEnter choice: ");
        scanf("%d",&choice);
        switch(choice)
        {
            case 1:
                if(db_created || db_updated)
                    {
                        printf("Database already created\n");
                    }
                else if(head == NULL)
                    {
                         printf("File list is empty. Cannot create database.\n");
                    }
                else
                    {
                        if(create_database(hash_table, head) == SUCCESS)
                        {
                            db_created = 1;
                        }
                    }
                break;
            case 2:
                display_database(hash_table);
                break;

            case 3: 
                printf("Enter word: ");
                scanf("%s", word);
                search_database(hash_table, word);
                break;

            case 4:
                printf("Enter file name: ");
                scanf("%s", filename);
                save_database(hash_table, filename);
                break;

            case 5:
                if(db_created || db_updated)
                {
                    printf("Database is not empty\n");
                }
                else
                {
                    printf("Enter saved file name: ");
                    scanf("%s", filename);
                    update_database(hash_table, filename);
                    db_updated = 1;
                }
                break;

            case 6:
                return SUCCESS;

            default:
                printf("Invalid choice.\n");
        }
    }
}