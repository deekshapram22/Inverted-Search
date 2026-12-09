#include "inverted_search.h"

int update_database(MainNode *hash_table[], char *filename)
{
    FILE *fp = fopen(filename, "r");
    if(fp == NULL)
        return FAILURE;
    char word[50];
    int file_count;
    while(fscanf(fp, "%s %d", word, &file_count) != EOF)
    {
        MainNode *new_main = malloc(sizeof(MainNode));
        if(new_main == NULL)
            return FAILURE;
        strcpy(new_main->word, word);
        new_main->file_count = file_count;
        new_main->sub_link = NULL;
        new_main->main_link = NULL;
        SubNode *last = NULL;
        for(int i = 0; i < file_count; i++)
        {
            SubNode *new_sub = malloc(sizeof(SubNode));
            if(new_sub == NULL)
                return FAILURE;
            fscanf(fp, "%s %d",
                   new_sub->fname,
                   &new_sub->word_count);
            new_sub->sub_link = NULL;
            if(new_main->sub_link == NULL)
            {
                new_main->sub_link = new_sub;
            }
            else
            {
                last->sub_link = new_sub;
            }
            last = new_sub;
        }
        int index;
        if(isalpha(word[0]))
            index = tolower(word[0]) - 'a';
        else
            index = 26;
        new_main->main_link = hash_table[index];
        hash_table[index] = new_main;
    }
    fclose(fp);
    printf("Database updated successfully\n");
    return SUCCESS;
}





