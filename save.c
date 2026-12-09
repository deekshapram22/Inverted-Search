#include "inverted_search.h"

int save_database(MainNode *hash_table[], char *filename)
{
    FILE *fp = fopen(filename, "w");
    if(fp == NULL)
        return FAILURE;
    for(int i = 0; i < HASH_SIZE; i++)
    {
        MainNode *temp = hash_table[i];
        while(temp)
        {
            fprintf(fp, "%s %d ",
                    temp->word,
                    temp->file_count);
            SubNode *s_temp = temp->sub_link;
            while(s_temp)
            {
                fprintf(fp, "%s %d ",
                        s_temp->fname,
                        s_temp->word_count);
                s_temp = s_temp->sub_link;
            }
            fprintf(fp, "\n");
            temp = temp->main_link;
        }
    }
    fclose(fp);
    printf("Database saved successfully\n");
    return SUCCESS;
}